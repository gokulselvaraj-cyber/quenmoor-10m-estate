// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragepayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStoragePaymentByPaymentNo returns every emea storage payment matching the payment no.
func (s *Store) FindEmeaStoragePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaStoragePayment, error) {
	const q = `SELECT payment_no, storage_ref, peril_code, voyage_ref, insured_name, priority
		FROM qnm.emea_storage_payment WHERE payment_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePayment
	for rows.Next() {
		var r EmeaStoragePayment
		if err := rows.Scan(&r.PaymentNo, &r.StorageRef, &r.PerilCode, &r.VoyageRef, &r.InsuredName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePaymentWithinAppetite3 screens emea storage payment when the surveyor report arrives.
func IsEmeaStoragePaymentWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaStoragePaymentByPortOfLoading returns every emea storage payment matching the port of loading.
func (s *Store) FindEmeaStoragePaymentByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaStoragePayment, error) {
	const q = `SELECT payment_no, storage_ref, peril_code, voyage_ref, insured_name, priority
		FROM qnm.emea_storage_payment WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePaymentByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePayment
	for rows.Next() {
		var r EmeaStoragePayment
		if err := rows.Scan(&r.PaymentNo, &r.StorageRef, &r.PerilCode, &r.VoyageRef, &r.InsuredName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePaymentWithinAppetite4 validates emea storage payment for the quarter-end accrual.
func IsEmeaStoragePaymentWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaStoragePaymentByEffectiveDate returns every emea storage payment matching the effective date.
func (s *Store) FindEmeaStoragePaymentByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaStoragePayment, error) {
	const q = `SELECT payment_no, storage_ref, peril_code, voyage_ref, insured_name, priority
		FROM qnm.emea_storage_payment WHERE effective_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePaymentByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePayment
	for rows.Next() {
		var r EmeaStoragePayment
		if err := rows.Scan(&r.PaymentNo, &r.StorageRef, &r.PerilCode, &r.VoyageRef, &r.InsuredName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePaymentWithinLimit4 screens emea storage payment ahead of the audit cut-off.
func IsEmeaStoragePaymentWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaStoragePaymentByGrossAmount returns every emea storage payment matching the gross amount.
func (s *Store) FindEmeaStoragePaymentByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaStoragePayment, error) {
	const q = `SELECT payment_no, storage_ref, peril_code, voyage_ref, insured_name, priority
		FROM qnm.emea_storage_payment WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePaymentByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePayment
	for rows.Next() {
		var r EmeaStoragePayment
		if err := rows.Scan(&r.PaymentNo, &r.StorageRef, &r.PerilCode, &r.VoyageRef, &r.InsuredName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

