// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea broker endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerEndorsementByEndorsementNo returns every emea broker endorsement matching the endorsement no.
func (s *Store) FindEmeaBrokerEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaBrokerEndorsement, error) {
	const q = `SELECT endorsement_no, broker_ref, gross_amount, container_count, settlement_date, currency_code
		FROM qnm.emea_broker_endorsement WHERE endorsement_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerEndorsement
	for rows.Next() {
		var r EmeaBrokerEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.BrokerRef, &r.GrossAmount, &r.ContainerCount, &r.SettlementDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerEndorsementByEffectiveDate returns every emea broker endorsement matching the effective date.
func (s *Store) FindEmeaBrokerEndorsementByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaBrokerEndorsement, error) {
	const q = `SELECT endorsement_no, broker_ref, gross_amount, container_count, settlement_date, currency_code
		FROM qnm.emea_broker_endorsement WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerEndorsementByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerEndorsement
	for rows.Next() {
		var r EmeaBrokerEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.BrokerRef, &r.GrossAmount, &r.ContainerCount, &r.SettlementDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerEndorsementByInsuredName returns every emea broker endorsement matching the insured name.
func (s *Store) FindEmeaBrokerEndorsementByInsuredName(ctx context.Context, insuredName string) ([]EmeaBrokerEndorsement, error) {
	const q = `SELECT endorsement_no, broker_ref, gross_amount, container_count, settlement_date, currency_code
		FROM qnm.emea_broker_endorsement WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerEndorsementByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerEndorsement
	for rows.Next() {
		var r EmeaBrokerEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.BrokerRef, &r.GrossAmount, &r.ContainerCount, &r.SettlementDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

