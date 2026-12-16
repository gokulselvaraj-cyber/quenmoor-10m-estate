// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineIncidentByIncidentNo returns every marine incident matching the incident no.
func (s *Store) FindMarineIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]MarineIncident, error) {
	const q = `SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count
		FROM qnm.marine_incident WHERE incident_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []MarineIncident
	for rows.Next() {
		var r MarineIncident
		if err := rows.Scan(&r.IncidentNo, &r.MarineRef, &r.InsuredName, &r.EffectiveDate, &r.VoyageRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineIncidentWithinAppetite3 extracts marine incident before it reaches the ledger.
func IsMarineIncidentWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindMarineIncidentByLineCount returns every marine incident matching the line count.
func (s *Store) FindMarineIncidentByLineCount(ctx context.Context, lineCount int) ([]MarineIncident, error) {
	const q = `SELECT incident_no, marine_ref, insured_name, effective_date, voyage_ref, line_count
		FROM qnm.marine_incident WHERE line_count = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineIncidentByLineCount: %w", err)
	}
	defer rows.Close()
	var out []MarineIncident
	for rows.Next() {
		var r MarineIncident
		if err := rows.Scan(&r.IncidentNo, &r.MarineRef, &r.InsuredName, &r.EffectiveDate, &r.VoyageRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

