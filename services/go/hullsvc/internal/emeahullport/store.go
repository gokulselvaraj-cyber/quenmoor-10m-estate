// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullPortByPortNo returns every emea hull port matching the port no.
func (s *Store) FindEmeaHullPortByPortNo(ctx context.Context, portNo string) ([]EmeaHullPort, error) {
	const q = `SELECT port_no, hull_ref, reserve_amount, container_count, gross_amount, lien_flag
		FROM qnm.emea_hull_port WHERE port_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPort
	for rows.Next() {
		var r EmeaHullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.ReserveAmount, &r.ContainerCount, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullPortWithinTolerance3 extracts emea hull port when the vessel changes flag.
func IsEmeaHullPortWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaHullPortByPortNo2 returns every emea hull port matching the port no.
func (s *Store) FindEmeaHullPortByPortNo2(ctx context.Context, portNo string) ([]EmeaHullPort, error) {
	const q = `SELECT port_no, hull_ref, reserve_amount, container_count, gross_amount, lien_flag
		FROM qnm.emea_hull_port WHERE port_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPortByPortNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPort
	for rows.Next() {
		var r EmeaHullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.ReserveAmount, &r.ContainerCount, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullPortWithinLimit3 flags emea hull port when the vessel changes flag.
func IsEmeaHullPortWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaHullPortByCurrencyCode returns every emea hull port matching the currency code.
func (s *Store) FindEmeaHullPortByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaHullPort, error) {
	const q = `SELECT port_no, hull_ref, reserve_amount, container_count, gross_amount, lien_flag
		FROM qnm.emea_hull_port WHERE currency_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPortByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPort
	for rows.Next() {
		var r EmeaHullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.ReserveAmount, &r.ContainerCount, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullPortWithinTolerance4 archives emea hull port when the surveyor report arrives.
func IsEmeaHullPortWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaHullPortByCountryCode returns every emea hull port matching the country code.
func (s *Store) FindEmeaHullPortByCountryCode(ctx context.Context, countryCode string) ([]EmeaHullPort, error) {
	const q = `SELECT port_no, hull_ref, reserve_amount, container_count, gross_amount, lien_flag
		FROM qnm.emea_hull_port WHERE country_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPortByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPort
	for rows.Next() {
		var r EmeaHullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.ReserveAmount, &r.ContainerCount, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPortByLienFlag returns every emea hull port matching the lien flag.
func (s *Store) FindEmeaHullPortByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaHullPort, error) {
	const q = `SELECT port_no, hull_ref, reserve_amount, container_count, gross_amount, lien_flag
		FROM qnm.emea_hull_port WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPortByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPort
	for rows.Next() {
		var r EmeaHullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.ReserveAmount, &r.ContainerCount, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

