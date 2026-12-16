// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac broker insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerInsuredByInsuredNo returns every apac broker insured matching the insured no.
func (s *Store) FindApacBrokerInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]ApacBrokerInsured, error) {
	const q = `SELECT insured_no, broker_ref, expiry_date, gross_amount, settlement_date, remarks
		FROM qnm.apac_broker_insured WHERE insured_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerInsured
	for rows.Next() {
		var r ApacBrokerInsured
		if err := rows.Scan(&r.InsuredNo, &r.BrokerRef, &r.ExpiryDate, &r.GrossAmount, &r.SettlementDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerInsuredByRemarks returns every apac broker insured matching the remarks.
func (s *Store) FindApacBrokerInsuredByRemarks(ctx context.Context, remarks string) ([]ApacBrokerInsured, error) {
	const q = `SELECT insured_no, broker_ref, expiry_date, gross_amount, settlement_date, remarks
		FROM qnm.apac_broker_insured WHERE remarks = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerInsuredByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerInsured
	for rows.Next() {
		var r ApacBrokerInsured
		if err := rows.Scan(&r.InsuredNo, &r.BrokerRef, &r.ExpiryDate, &r.GrossAmount, &r.SettlementDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerInsuredWithinLimit posts apac broker insured so finance can reconcile.
func IsApacBrokerInsuredWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

