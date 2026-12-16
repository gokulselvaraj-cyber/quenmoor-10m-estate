// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagepayment

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads storage payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStoragePaymentByPaymentNo returns every storage payment matching the payment no.
func (s *Store) FindStoragePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]StoragePayment, error) {
	const q = `SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount
		FROM qnm.storage_payment WHERE payment_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []StoragePayment
	for rows.Next() {
		var r StoragePayment
		if err := rows.Scan(&r.PaymentNo, &r.StorageRef, &r.VoyageRef, &r.CreatedTs, &r.InsuredName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStoragePaymentByVoyageRef returns every storage payment matching the voyage ref.
func (s *Store) FindStoragePaymentByVoyageRef(ctx context.Context, voyageRef string) ([]StoragePayment, error) {
	const q = `SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount
		FROM qnm.storage_payment WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePaymentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []StoragePayment
	for rows.Next() {
		var r StoragePayment
		if err := rows.Scan(&r.PaymentNo, &r.StorageRef, &r.VoyageRef, &r.CreatedTs, &r.InsuredName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

