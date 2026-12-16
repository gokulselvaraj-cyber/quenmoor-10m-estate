// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreIncidentByIncidentNo returns every offshore incident matching the incident no.
func (s *Store) FindOffshoreIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]OffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount
		FROM qnm.offshore_incident WHERE incident_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreIncident
	for rows.Next() {
		var r OffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.LienFlag, &r.LineCount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreIncidentByReserveAmount returns every offshore incident matching the reserve amount.
func (s *Store) FindOffshoreIncidentByReserveAmount(ctx context.Context, reserveAmount float64) ([]OffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount
		FROM qnm.offshore_incident WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreIncidentByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreIncident
	for rows.Next() {
		var r OffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.LienFlag, &r.LineCount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreIncidentByOffshoreRef returns every offshore incident matching the offshore ref.
func (s *Store) FindOffshoreIncidentByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount
		FROM qnm.offshore_incident WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreIncidentByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreIncident
	for rows.Next() {
		var r OffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.LienFlag, &r.LineCount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreIncidentByLienFlag returns every offshore incident matching the lien flag.
func (s *Store) FindOffshoreIncidentByLienFlag(ctx context.Context, lienFlag bool) ([]OffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount
		FROM qnm.offshore_incident WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreIncidentByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreIncident
	for rows.Next() {
		var r OffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.LienFlag, &r.LineCount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreIncidentByPortOfLoading returns every offshore incident matching the port of loading.
func (s *Store) FindOffshoreIncidentByPortOfLoading(ctx context.Context, portOfLoading string) ([]OffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount
		FROM qnm.offshore_incident WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreIncidentByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []OffshoreIncident
	for rows.Next() {
		var r OffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.LienFlag, &r.LineCount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreIncidentByIncidentNo2 returns every offshore incident matching the incident no.
func (s *Store) FindOffshoreIncidentByIncidentNo2(ctx context.Context, incidentNo string) ([]OffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount
		FROM qnm.offshore_incident WHERE incident_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreIncidentByIncidentNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreIncident
	for rows.Next() {
		var r OffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.LienFlag, &r.LineCount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreIncidentByBrokerRef returns every offshore incident matching the broker ref.
func (s *Store) FindOffshoreIncidentByBrokerRef(ctx context.Context, brokerRef string) ([]OffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, lien_flag, line_count, port_of_loading, reserve_amount
		FROM qnm.offshore_incident WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreIncidentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreIncident
	for rows.Next() {
		var r OffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.LienFlag, &r.LineCount, &r.PortOfLoading, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreIncidentWithinAuthority6 reconciles offshore incident when the vessel changes flag.
func IsOffshoreIncidentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsOffshoreIncidentWithinLimit enriches offshore incident when the vessel changes flag.
func IsOffshoreIncidentWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

