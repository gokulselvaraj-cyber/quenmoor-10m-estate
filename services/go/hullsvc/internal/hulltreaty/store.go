// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulltreaty

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads hull treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullTreatyByTreatyNo returns every hull treaty matching the treaty no.
func (s *Store) FindHullTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]HullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, sum_insured, settlement_date, peril_code, port_of_loading
		FROM qnm.hull_treaty WHERE treaty_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []HullTreaty
	for rows.Next() {
		var r HullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.SumInsured, &r.SettlementDate, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullTreatyByApprovedFlag returns every hull treaty matching the approved flag.
func (s *Store) FindHullTreatyByApprovedFlag(ctx context.Context, approvedFlag bool) ([]HullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, sum_insured, settlement_date, peril_code, port_of_loading
		FROM qnm.hull_treaty WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullTreatyByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []HullTreaty
	for rows.Next() {
		var r HullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.SumInsured, &r.SettlementDate, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullTreatyBySettlementDate returns every hull treaty matching the settlement date.
func (s *Store) FindHullTreatyBySettlementDate(ctx context.Context, settlementDate time.Time) ([]HullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, sum_insured, settlement_date, peril_code, port_of_loading
		FROM qnm.hull_treaty WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullTreatyBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []HullTreaty
	for rows.Next() {
		var r HullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.SumInsured, &r.SettlementDate, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullTreatyBySettlementDate2 returns every hull treaty matching the settlement date.
func (s *Store) FindHullTreatyBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]HullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, sum_insured, settlement_date, peril_code, port_of_loading
		FROM qnm.hull_treaty WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullTreatyBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []HullTreaty
	for rows.Next() {
		var r HullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.SumInsured, &r.SettlementDate, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullTreatyBySettlementDate3 returns every hull treaty matching the settlement date.
func (s *Store) FindHullTreatyBySettlementDate3(ctx context.Context, settlementDate time.Time) ([]HullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, sum_insured, settlement_date, peril_code, port_of_loading
		FROM qnm.hull_treaty WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullTreatyBySettlementDate3: %w", err)
	}
	defer rows.Close()
	var out []HullTreaty
	for rows.Next() {
		var r HullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.SumInsured, &r.SettlementDate, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullTreatyByReserveAmount returns every hull treaty matching the reserve amount.
func (s *Store) FindHullTreatyByReserveAmount(ctx context.Context, reserveAmount float64) ([]HullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, sum_insured, settlement_date, peril_code, port_of_loading
		FROM qnm.hull_treaty WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullTreatyByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []HullTreaty
	for rows.Next() {
		var r HullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.SumInsured, &r.SettlementDate, &r.PerilCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

