// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitylineslip

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea liability lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityLineslipByLineslipNo returns every emea liability lineslip matching the lineslip no.
func (s *Store) FindEmeaLiabilityLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaLiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, surveyor_ref, lien_flag, broker_ref, cancelled_flag
		FROM qnm.emea_liability_lineslip WHERE lineslip_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLineslip
	for rows.Next() {
		var r EmeaLiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.SurveyorRef, &r.LienFlag, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityLineslipByRatePct returns every emea liability lineslip matching the rate pct.
func (s *Store) FindEmeaLiabilityLineslipByRatePct(ctx context.Context, ratePct float64) ([]EmeaLiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, surveyor_ref, lien_flag, broker_ref, cancelled_flag
		FROM qnm.emea_liability_lineslip WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLineslipByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLineslip
	for rows.Next() {
		var r EmeaLiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.SurveyorRef, &r.LienFlag, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityLineslipByStatusCode returns every emea liability lineslip matching the status code.
func (s *Store) FindEmeaLiabilityLineslipByStatusCode(ctx context.Context, statusCode string) ([]EmeaLiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, surveyor_ref, lien_flag, broker_ref, cancelled_flag
		FROM qnm.emea_liability_lineslip WHERE status_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLineslipByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLineslip
	for rows.Next() {
		var r EmeaLiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.SurveyorRef, &r.LienFlag, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityLineslipByRatePct2 returns every emea liability lineslip matching the rate pct.
func (s *Store) FindEmeaLiabilityLineslipByRatePct2(ctx context.Context, ratePct float64) ([]EmeaLiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, surveyor_ref, lien_flag, broker_ref, cancelled_flag
		FROM qnm.emea_liability_lineslip WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLineslipByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLineslip
	for rows.Next() {
		var r EmeaLiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.SurveyorRef, &r.LienFlag, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityLineslipByVoyageRef returns every emea liability lineslip matching the voyage ref.
func (s *Store) FindEmeaLiabilityLineslipByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaLiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, surveyor_ref, lien_flag, broker_ref, cancelled_flag
		FROM qnm.emea_liability_lineslip WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLineslipByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLineslip
	for rows.Next() {
		var r EmeaLiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.SurveyorRef, &r.LienFlag, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

