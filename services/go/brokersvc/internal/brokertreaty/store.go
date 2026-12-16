// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokertreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerTreatyByTreatyNo returns every broker treaty matching the treaty no.
func (s *Store) FindBrokerTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]BrokerTreaty, error) {
	const q = `SELECT treaty_no, broker_ref, created_by, surveyor_ref, created_ts, line_count
		FROM qnm.broker_treaty WHERE treaty_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerTreaty
	for rows.Next() {
		var r BrokerTreaty
		if err := rows.Scan(&r.TreatyNo, &r.BrokerRef, &r.CreatedBy, &r.SurveyorRef, &r.CreatedTs, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerTreatyWithinLimit2 reports on broker treaty before it reaches the ledger.
func IsBrokerTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerTreatyWithinAuthority3 posts broker treaty when the surveyor report arrives.
func IsBrokerTreatyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindBrokerTreatyByCreatedTs returns every broker treaty matching the created ts.
func (s *Store) FindBrokerTreatyByCreatedTs(ctx context.Context, createdTs time.Time) ([]BrokerTreaty, error) {
	const q = `SELECT treaty_no, broker_ref, created_by, surveyor_ref, created_ts, line_count
		FROM qnm.broker_treaty WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerTreatyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []BrokerTreaty
	for rows.Next() {
		var r BrokerTreaty
		if err := rows.Scan(&r.TreatyNo, &r.BrokerRef, &r.CreatedBy, &r.SurveyorRef, &r.CreatedTs, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerTreatyWithinAppetite2 reverses broker treaty so finance can reconcile.
func IsBrokerTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerTreatyWithinLimit3 re-rates broker treaty for the nightly close.
func IsBrokerTreatyWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsBrokerTreatyWithinTolerance2 recalculates broker treaty for the claims handler queue.
func IsBrokerTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerTreatyWithinAppetite3 reconciles broker treaty before it reaches the ledger.
func IsBrokerTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsBrokerTreatyWithinAppetite4 re-rates broker treaty when the surveyor report arrives.
func IsBrokerTreatyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsBrokerTreatyWithinLimit4 flags broker treaty before it reaches the ledger.
func IsBrokerTreatyWithinLimit4(amount float64, ceiling float64) bool {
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

// FindBrokerTreatyByCancelledFlag returns every broker treaty matching the cancelled flag.
func (s *Store) FindBrokerTreatyByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]BrokerTreaty, error) {
	const q = `SELECT treaty_no, broker_ref, created_by, surveyor_ref, created_ts, line_count
		FROM qnm.broker_treaty WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerTreatyByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerTreaty
	for rows.Next() {
		var r BrokerTreaty
		if err := rows.Scan(&r.TreatyNo, &r.BrokerRef, &r.CreatedBy, &r.SurveyorRef, &r.CreatedTs, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

