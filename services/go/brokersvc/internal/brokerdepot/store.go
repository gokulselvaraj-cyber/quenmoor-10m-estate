// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerdepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerDepotByDepotNo returns every broker depot matching the depot no.
func (s *Store) FindBrokerDepotByDepotNo(ctx context.Context, depotNo string) ([]BrokerDepot, error) {
	const q = `SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks
		FROM qnm.broker_depot WHERE depot_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerDepot
	for rows.Next() {
		var r BrokerDepot
		if err := rows.Scan(&r.DepotNo, &r.BrokerRef, &r.PortOfLoading, &r.ApprovedFlag, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerDepotByEffectiveDate returns every broker depot matching the effective date.
func (s *Store) FindBrokerDepotByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]BrokerDepot, error) {
	const q = `SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks
		FROM qnm.broker_depot WHERE effective_date = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDepotByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerDepot
	for rows.Next() {
		var r BrokerDepot
		if err := rows.Scan(&r.DepotNo, &r.BrokerRef, &r.PortOfLoading, &r.ApprovedFlag, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerDepotWithinTolerance2 reports on broker depot for the claims handler queue.
func IsBrokerDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindBrokerDepotByDepotNo2 returns every broker depot matching the depot no.
func (s *Store) FindBrokerDepotByDepotNo2(ctx context.Context, depotNo string) ([]BrokerDepot, error) {
	const q = `SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks
		FROM qnm.broker_depot WHERE depot_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDepotByDepotNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerDepot
	for rows.Next() {
		var r BrokerDepot
		if err := rows.Scan(&r.DepotNo, &r.BrokerRef, &r.PortOfLoading, &r.ApprovedFlag, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerDepotByCancelledFlag returns every broker depot matching the cancelled flag.
func (s *Store) FindBrokerDepotByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]BrokerDepot, error) {
	const q = `SELECT depot_no, broker_ref, port_of_loading, approved_flag, line_count, remarks
		FROM qnm.broker_depot WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDepotByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerDepot
	for rows.Next() {
		var r BrokerDepot
		if err := rows.Scan(&r.DepotNo, &r.BrokerRef, &r.PortOfLoading, &r.ApprovedFlag, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

