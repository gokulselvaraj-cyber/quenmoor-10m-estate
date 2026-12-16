// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokersettlement

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads broker settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerSettlementBySettlementNo returns every broker settlement matching the settlement no.
func (s *Store) FindBrokerSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]BrokerSettlement, error) {
	const q = `SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag
		FROM qnm.broker_settlement WHERE settlement_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerSettlement
	for rows.Next() {
		var r BrokerSettlement
		if err := rows.Scan(&r.SettlementNo, &r.BrokerRef, &r.PerilCode, &r.Quantity, &r.ReserveAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerSettlementByBrokerRef returns every broker settlement matching the broker ref.
func (s *Store) FindBrokerSettlementByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerSettlement, error) {
	const q = `SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag
		FROM qnm.broker_settlement WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSettlementByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerSettlement
	for rows.Next() {
		var r BrokerSettlement
		if err := rows.Scan(&r.SettlementNo, &r.BrokerRef, &r.PerilCode, &r.Quantity, &r.ReserveAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerSettlementByRemarks returns every broker settlement matching the remarks.
func (s *Store) FindBrokerSettlementByRemarks(ctx context.Context, remarks string) ([]BrokerSettlement, error) {
	const q = `SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag
		FROM qnm.broker_settlement WHERE remarks = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSettlementByRemarks: %w", err)
	}
	defer rows.Close()
	var out []BrokerSettlement
	for rows.Next() {
		var r BrokerSettlement
		if err := rows.Scan(&r.SettlementNo, &r.BrokerRef, &r.PerilCode, &r.Quantity, &r.ReserveAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerSettlementByQuantity returns every broker settlement matching the quantity.
func (s *Store) FindBrokerSettlementByQuantity(ctx context.Context, quantity int) ([]BrokerSettlement, error) {
	const q = `SELECT settlement_no, broker_ref, peril_code, quantity, reserve_amount, lien_flag
		FROM qnm.broker_settlement WHERE quantity = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSettlementByQuantity: %w", err)
	}
	defer rows.Close()
	var out []BrokerSettlement
	for rows.Next() {
		var r BrokerSettlement
		if err := rows.Scan(&r.SettlementNo, &r.BrokerRef, &r.PerilCode, &r.Quantity, &r.ReserveAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

