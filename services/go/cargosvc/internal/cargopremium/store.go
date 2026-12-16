// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargopremium

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads cargo premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoPremiumByPremiumNo returns every cargo premium matching the premium no.
func (s *Store) FindCargoPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]CargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge
		FROM qnm.cargo_premium WHERE premium_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []CargoPremium
	for rows.Next() {
		var r CargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.CreatedTs, &r.Priority, &r.LineCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoPremiumByCreatedTs returns every cargo premium matching the created ts.
func (s *Store) FindCargoPremiumByCreatedTs(ctx context.Context, createdTs time.Time) ([]CargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge
		FROM qnm.cargo_premium WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPremiumByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []CargoPremium
	for rows.Next() {
		var r CargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.CreatedTs, &r.Priority, &r.LineCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoPremiumByCreatedTs2 returns every cargo premium matching the created ts.
func (s *Store) FindCargoPremiumByCreatedTs2(ctx context.Context, createdTs time.Time) ([]CargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge
		FROM qnm.cargo_premium WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPremiumByCreatedTs2: %w", err)
	}
	defer rows.Close()
	var out []CargoPremium
	for rows.Next() {
		var r CargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.CreatedTs, &r.Priority, &r.LineCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoPremiumBySurveyorRef returns every cargo premium matching the surveyor ref.
func (s *Store) FindCargoPremiumBySurveyorRef(ctx context.Context, surveyorRef string) ([]CargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge
		FROM qnm.cargo_premium WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPremiumBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []CargoPremium
	for rows.Next() {
		var r CargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.CreatedTs, &r.Priority, &r.LineCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

