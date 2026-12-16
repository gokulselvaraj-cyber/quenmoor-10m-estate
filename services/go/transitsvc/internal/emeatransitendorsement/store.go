// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitendorsement

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea transit endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitEndorsementByEndorsementNo returns every emea transit endorsement matching the endorsement no.
func (s *Store) FindEmeaTransitEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaTransitEndorsement, error) {
	const q = `SELECT endorsement_no, transit_ref, port_of_discharge, vessel_name, remarks, peril_code
		FROM qnm.emea_transit_endorsement WHERE endorsement_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitEndorsement
	for rows.Next() {
		var r EmeaTransitEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.TransitRef, &r.PortOfDischarge, &r.VesselName, &r.Remarks, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitEndorsementByCurrencyCode returns every emea transit endorsement matching the currency code.
func (s *Store) FindEmeaTransitEndorsementByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaTransitEndorsement, error) {
	const q = `SELECT endorsement_no, transit_ref, port_of_discharge, vessel_name, remarks, peril_code
		FROM qnm.emea_transit_endorsement WHERE currency_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitEndorsementByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitEndorsement
	for rows.Next() {
		var r EmeaTransitEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.TransitRef, &r.PortOfDischarge, &r.VesselName, &r.Remarks, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitEndorsementByBrokerRef returns every emea transit endorsement matching the broker ref.
func (s *Store) FindEmeaTransitEndorsementByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaTransitEndorsement, error) {
	const q = `SELECT endorsement_no, transit_ref, port_of_discharge, vessel_name, remarks, peril_code
		FROM qnm.emea_transit_endorsement WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitEndorsementByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitEndorsement
	for rows.Next() {
		var r EmeaTransitEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.TransitRef, &r.PortOfDischarge, &r.VesselName, &r.Remarks, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

