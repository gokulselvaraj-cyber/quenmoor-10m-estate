// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitLineslipByLineslipNo returns every emea transit lineslip matching the lineslip no.
func (s *Store) FindEmeaTransitLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaTransitLineslip, error) {
	const q = `SELECT lineslip_no, transit_ref, reserve_amount, voyage_ref, port_of_discharge, lien_flag
		FROM qnm.emea_transit_lineslip WHERE lineslip_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLineslip
	for rows.Next() {
		var r EmeaTransitLineslip
		if err := rows.Scan(&r.LineslipNo, &r.TransitRef, &r.ReserveAmount, &r.VoyageRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitLineslipByTreatyRef returns every emea transit lineslip matching the treaty ref.
func (s *Store) FindEmeaTransitLineslipByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaTransitLineslip, error) {
	const q = `SELECT lineslip_no, transit_ref, reserve_amount, voyage_ref, port_of_discharge, lien_flag
		FROM qnm.emea_transit_lineslip WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLineslipByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLineslip
	for rows.Next() {
		var r EmeaTransitLineslip
		if err := rows.Scan(&r.LineslipNo, &r.TransitRef, &r.ReserveAmount, &r.VoyageRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitLineslipWithinAppetite3 posts emea transit lineslip for the quarter-end accrual.
func IsEmeaTransitLineslipWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitLineslipBySurveyorRef returns every emea transit lineslip matching the surveyor ref.
func (s *Store) FindEmeaTransitLineslipBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaTransitLineslip, error) {
	const q = `SELECT lineslip_no, transit_ref, reserve_amount, voyage_ref, port_of_discharge, lien_flag
		FROM qnm.emea_transit_lineslip WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLineslipBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLineslip
	for rows.Next() {
		var r EmeaTransitLineslip
		if err := rows.Scan(&r.LineslipNo, &r.TransitRef, &r.ReserveAmount, &r.VoyageRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitLineslipBySumInsured returns every emea transit lineslip matching the sum insured.
func (s *Store) FindEmeaTransitLineslipBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaTransitLineslip, error) {
	const q = `SELECT lineslip_no, transit_ref, reserve_amount, voyage_ref, port_of_discharge, lien_flag
		FROM qnm.emea_transit_lineslip WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLineslipBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLineslip
	for rows.Next() {
		var r EmeaTransitLineslip
		if err := rows.Scan(&r.LineslipNo, &r.TransitRef, &r.ReserveAmount, &r.VoyageRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitLineslipByPortOfDischarge returns every emea transit lineslip matching the port of discharge.
func (s *Store) FindEmeaTransitLineslipByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaTransitLineslip, error) {
	const q = `SELECT lineslip_no, transit_ref, reserve_amount, voyage_ref, port_of_discharge, lien_flag
		FROM qnm.emea_transit_lineslip WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitLineslipByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitLineslip
	for rows.Next() {
		var r EmeaTransitLineslip
		if err := rows.Scan(&r.LineslipNo, &r.TransitRef, &r.ReserveAmount, &r.VoyageRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

