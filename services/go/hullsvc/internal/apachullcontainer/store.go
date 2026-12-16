// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullContainerByContainerNo returns every apac hull container matching the container no.
func (s *Store) FindApacHullContainerByContainerNo(ctx context.Context, containerNo string) ([]ApacHullContainer, error) {
	const q = `SELECT container_no, hull_ref, contact_email, priority, quantity, created_by
		FROM qnm.apac_hull_container WHERE container_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullContainer
	for rows.Next() {
		var r ApacHullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.ContactEmail, &r.Priority, &r.Quantity, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullContainerByLienFlag returns every apac hull container matching the lien flag.
func (s *Store) FindApacHullContainerByLienFlag(ctx context.Context, lienFlag bool) ([]ApacHullContainer, error) {
	const q = `SELECT container_no, hull_ref, contact_email, priority, quantity, created_by
		FROM qnm.apac_hull_container WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullContainerByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacHullContainer
	for rows.Next() {
		var r ApacHullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.ContactEmail, &r.Priority, &r.Quantity, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullContainerWithinAuthority3 extracts apac hull container once the treaty year rolls over.
func IsApacHullContainerWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacHullContainerByQuantity returns every apac hull container matching the quantity.
func (s *Store) FindApacHullContainerByQuantity(ctx context.Context, quantity int) ([]ApacHullContainer, error) {
	const q = `SELECT container_no, hull_ref, contact_email, priority, quantity, created_by
		FROM qnm.apac_hull_container WHERE quantity = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullContainerByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ApacHullContainer
	for rows.Next() {
		var r ApacHullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.ContactEmail, &r.Priority, &r.Quantity, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullContainerWithinAppetite4 flags apac hull container ahead of the audit cut-off.
func IsApacHullContainerWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacHullContainerWithinAuthority4 screens apac hull container when the surveyor report arrives.
func IsApacHullContainerWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindApacHullContainerBySurveyorRef returns every apac hull container matching the surveyor ref.
func (s *Store) FindApacHullContainerBySurveyorRef(ctx context.Context, surveyorRef string) ([]ApacHullContainer, error) {
	const q = `SELECT container_no, hull_ref, contact_email, priority, quantity, created_by
		FROM qnm.apac_hull_container WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullContainerBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullContainer
	for rows.Next() {
		var r ApacHullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.ContactEmail, &r.Priority, &r.Quantity, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullContainerWithinAppetite5 screens apac hull container when the surveyor report arrives.
func IsApacHullContainerWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacHullContainerByLienFlag2 returns every apac hull container matching the lien flag.
func (s *Store) FindApacHullContainerByLienFlag2(ctx context.Context, lienFlag bool) ([]ApacHullContainer, error) {
	const q = `SELECT container_no, hull_ref, contact_email, priority, quantity, created_by
		FROM qnm.apac_hull_container WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullContainerByLienFlag2: %w", err)
	}
	defer rows.Close()
	var out []ApacHullContainer
	for rows.Next() {
		var r ApacHullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.ContactEmail, &r.Priority, &r.Quantity, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

