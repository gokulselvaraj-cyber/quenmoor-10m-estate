// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojecttariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectTariffByTariffNo returns every emea project tariff matching the tariff no.
func (s *Store) FindEmeaProjectTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaProjectTariff, error) {
	const q = `SELECT tariff_no, project_ref, container_count, net_amount, surveyor_ref, broker_ref
		FROM qnm.emea_project_tariff WHERE tariff_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectTariff
	for rows.Next() {
		var r EmeaProjectTariff
		if err := rows.Scan(&r.TariffNo, &r.ProjectRef, &r.ContainerCount, &r.NetAmount, &r.SurveyorRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectTariffWithinAuthority2 flags emea project tariff ahead of the audit cut-off.
func IsEmeaProjectTariffWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinTolerance2 reports on emea project tariff after the broker amends the slip.
func IsEmeaProjectTariffWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinLimit4 reconciles emea project tariff when the vessel changes flag.
func IsEmeaProjectTariffWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaProjectTariffWithinAuthority3 allocates emea project tariff for the nightly close.
func IsEmeaProjectTariffWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectTariffByContactEmail returns every emea project tariff matching the contact email.
func (s *Store) FindEmeaProjectTariffByContactEmail(ctx context.Context, contactEmail string) ([]EmeaProjectTariff, error) {
	const q = `SELECT tariff_no, project_ref, container_count, net_amount, surveyor_ref, broker_ref
		FROM qnm.emea_project_tariff WHERE contact_email = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectTariffByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectTariff
	for rows.Next() {
		var r EmeaProjectTariff
		if err := rows.Scan(&r.TariffNo, &r.ProjectRef, &r.ContainerCount, &r.NetAmount, &r.SurveyorRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectTariffWithinAppetite loads emea project tariff for the quarter-end accrual.
func IsEmeaProjectTariffWithinAppetite(amount float64, ceiling float64) bool {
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

