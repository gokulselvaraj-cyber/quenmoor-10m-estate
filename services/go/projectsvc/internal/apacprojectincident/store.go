// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac project incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectIncidentByIncidentNo returns every apac project incident matching the incident no.
func (s *Store) FindApacProjectIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]ApacProjectIncident, error) {
	const q = `SELECT incident_no, project_ref, settlement_date, broker_ref, expiry_date, priority
		FROM qnm.apac_project_incident WHERE incident_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectIncident
	for rows.Next() {
		var r ApacProjectIncident
		if err := rows.Scan(&r.IncidentNo, &r.ProjectRef, &r.SettlementDate, &r.BrokerRef, &r.ExpiryDate, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectIncidentWithinAuthority2 archives apac project incident for sanction screening.
func IsApacProjectIncidentWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

