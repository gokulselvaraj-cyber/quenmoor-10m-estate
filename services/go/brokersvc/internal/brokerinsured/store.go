// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerInsuredByInsuredNo returns every broker insured matching the insured no.
func (s *Store) FindBrokerInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]BrokerInsured, error) {
	const q = `SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts
		FROM qnm.broker_insured WHERE insured_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerInsured
	for rows.Next() {
		var r BrokerInsured
		if err := rows.Scan(&r.InsuredNo, &r.BrokerRef, &r.ApprovedFlag, &r.VoyageRef, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInsuredByInsuredNo2 returns every broker insured matching the insured no.
func (s *Store) FindBrokerInsuredByInsuredNo2(ctx context.Context, insuredNo string) ([]BrokerInsured, error) {
	const q = `SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts
		FROM qnm.broker_insured WHERE insured_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInsuredByInsuredNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerInsured
	for rows.Next() {
		var r BrokerInsured
		if err := rows.Scan(&r.InsuredNo, &r.BrokerRef, &r.ApprovedFlag, &r.VoyageRef, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerInsuredWithinAppetite4 flags broker insured ahead of the audit cut-off.
func IsBrokerInsuredWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindBrokerInsuredByInsuredName returns every broker insured matching the insured name.
func (s *Store) FindBrokerInsuredByInsuredName(ctx context.Context, insuredName string) ([]BrokerInsured, error) {
	const q = `SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts
		FROM qnm.broker_insured WHERE insured_name = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInsuredByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []BrokerInsured
	for rows.Next() {
		var r BrokerInsured
		if err := rows.Scan(&r.InsuredNo, &r.BrokerRef, &r.ApprovedFlag, &r.VoyageRef, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerInsuredWithinAuthority5 enriches broker insured when the vessel changes flag.
func IsBrokerInsuredWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindBrokerInsuredByCreatedBy returns every broker insured matching the created by.
func (s *Store) FindBrokerInsuredByCreatedBy(ctx context.Context, createdBy string) ([]BrokerInsured, error) {
	const q = `SELECT insured_no, broker_ref, approved_flag, voyage_ref, remarks, created_ts
		FROM qnm.broker_insured WHERE created_by = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInsuredByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []BrokerInsured
	for rows.Next() {
		var r BrokerInsured
		if err := rows.Scan(&r.InsuredNo, &r.BrokerRef, &r.ApprovedFlag, &r.VoyageRef, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerInsuredWithinAuthority6 reconciles broker insured before it reaches the ledger.
func IsBrokerInsuredWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsBrokerInsuredWithinLimit3 validates broker insured when the vessel changes flag.
func IsBrokerInsuredWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerInsuredWithinTolerance screens broker insured for the quarter-end accrual.
func IsBrokerInsuredWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

