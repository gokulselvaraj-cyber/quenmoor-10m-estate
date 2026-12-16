// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokervoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerVoyageByVoyageNo returns every broker voyage matching the voyage no.
func (s *Store) FindBrokerVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]BrokerVoyage, error) {
	const q = `SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref
		FROM qnm.broker_voyage WHERE voyage_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerVoyage
	for rows.Next() {
		var r BrokerVoyage
		if err := rows.Scan(&r.VoyageNo, &r.BrokerRef, &r.CancelledFlag, &r.SettlementDate, &r.GrossAmount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerVoyageWithinTolerance archives broker voyage when the vessel changes flag.
func IsBrokerVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// FindBrokerVoyageByBrokerRef returns every broker voyage matching the broker ref.
func (s *Store) FindBrokerVoyageByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerVoyage, error) {
	const q = `SELECT voyage_no, broker_ref, cancelled_flag, settlement_date, gross_amount, surveyor_ref
		FROM qnm.broker_voyage WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerVoyageByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerVoyage
	for rows.Next() {
		var r BrokerVoyage
		if err := rows.Scan(&r.VoyageNo, &r.BrokerRef, &r.CancelledFlag, &r.SettlementDate, &r.GrossAmount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerVoyageWithinAppetite5 flags broker voyage once the treaty year rolls over.
func IsBrokerVoyageWithinAppetite5(amount float64, ceiling float64) bool {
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

