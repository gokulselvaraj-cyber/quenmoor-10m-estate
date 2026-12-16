// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorebordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac offshore bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreBordereauByBordereauNo returns every apac offshore bordereau matching the bordereau no.
func (s *Store) FindApacOffshoreBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]ApacOffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, treaty_ref, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.apac_offshore_bordereau WHERE bordereau_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBordereau
	for rows.Next() {
		var r ApacOffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.TreatyRef, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreBordereauWithinAppetite2 reverses apac offshore bordereau before it reaches the ledger.
func IsApacOffshoreBordereauWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacOffshoreBordereauWithinAppetite3 posts apac offshore bordereau once the treaty year rolls over.
func IsApacOffshoreBordereauWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindApacOffshoreBordereauByTreatyRef returns every apac offshore bordereau matching the treaty ref.
func (s *Store) FindApacOffshoreBordereauByTreatyRef(ctx context.Context, treatyRef string) ([]ApacOffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, treaty_ref, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.apac_offshore_bordereau WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBordereauByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBordereau
	for rows.Next() {
		var r ApacOffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.TreatyRef, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreBordereauWithinLimit6 approves apac offshore bordereau ahead of the audit cut-off.
func IsApacOffshoreBordereauWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindApacOffshoreBordereauByRemarks returns every apac offshore bordereau matching the remarks.
func (s *Store) FindApacOffshoreBordereauByRemarks(ctx context.Context, remarks string) ([]ApacOffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, treaty_ref, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.apac_offshore_bordereau WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBordereauByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBordereau
	for rows.Next() {
		var r ApacOffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.TreatyRef, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreBordereauBySettlementDate returns every apac offshore bordereau matching the settlement date.
func (s *Store) FindApacOffshoreBordereauBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ApacOffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, treaty_ref, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.apac_offshore_bordereau WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBordereauBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBordereau
	for rows.Next() {
		var r ApacOffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.TreatyRef, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreBordereauByTreatyRef2 returns every apac offshore bordereau matching the treaty ref.
func (s *Store) FindApacOffshoreBordereauByTreatyRef2(ctx context.Context, treatyRef string) ([]ApacOffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, treaty_ref, settlement_date, reserve_amount, port_of_discharge
		FROM qnm.apac_offshore_bordereau WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBordereauByTreatyRef2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBordereau
	for rows.Next() {
		var r ApacOffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.TreatyRef, &r.SettlementDate, &r.ReserveAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

