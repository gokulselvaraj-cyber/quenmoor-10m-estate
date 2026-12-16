// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragepayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac storage payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStoragePaymentByPaymentNo returns every apac storage payment matching the payment no.
func (s *Store) FindApacStoragePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]ApacStoragePayment, error) {
	const q = `SELECT payment_no, storage_ref, contact_email, cargo_class, container_count, deductible_amount
		FROM qnm.apac_storage_payment WHERE payment_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStoragePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStoragePayment
	for rows.Next() {
		var r ApacStoragePayment
		if err := rows.Scan(&r.PaymentNo, &r.StorageRef, &r.ContactEmail, &r.CargoClass, &r.ContainerCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStoragePaymentByCreatedBy returns every apac storage payment matching the created by.
func (s *Store) FindApacStoragePaymentByCreatedBy(ctx context.Context, createdBy string) ([]ApacStoragePayment, error) {
	const q = `SELECT payment_no, storage_ref, contact_email, cargo_class, container_count, deductible_amount
		FROM qnm.apac_storage_payment WHERE created_by = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacStoragePaymentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacStoragePayment
	for rows.Next() {
		var r ApacStoragePayment
		if err := rows.Scan(&r.PaymentNo, &r.StorageRef, &r.ContactEmail, &r.CargoClass, &r.ContainerCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStoragePaymentWithinTolerance2 reports on apac storage payment for the claims handler queue.
func IsApacStoragePaymentWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindApacStoragePaymentByPerilCode returns every apac storage payment matching the peril code.
func (s *Store) FindApacStoragePaymentByPerilCode(ctx context.Context, perilCode string) ([]ApacStoragePayment, error) {
	const q = `SELECT payment_no, storage_ref, contact_email, cargo_class, container_count, deductible_amount
		FROM qnm.apac_storage_payment WHERE peril_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacStoragePaymentByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacStoragePayment
	for rows.Next() {
		var r ApacStoragePayment
		if err := rows.Scan(&r.PaymentNo, &r.StorageRef, &r.ContactEmail, &r.CargoClass, &r.ContainerCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStoragePaymentWithinAppetite2 recalculates apac storage payment so finance can reconcile.
func IsApacStoragePaymentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

