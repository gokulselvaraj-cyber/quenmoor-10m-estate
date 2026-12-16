// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo invoice inputs as supplied by the quoting front ends.
struct EmeaCargoInvoiceInput {
    std::string invoice_no{};
    std::string cargo_ref{};
    double gross_amount{};
    std::string expiry_date{};
    std::string created_ts{};
    int line_count{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string voyage_ref{};
    int container_count{};
};

/// EmeaCargoInvoiceRater reports on emea cargo invoice for the quarter-end accrual.
class EmeaCargoInvoiceRater {
public:
    explicit EmeaCargoInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoInvoiceInput& in) const;
    double rateReserve(const EmeaCargoInvoiceInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoInvoiceInput& in) const;
    double rateLevyForPeril(const EmeaCargoInvoiceInput& in) const;
    double rateLoadingForTerm(const EmeaCargoInvoiceInput& in) const;
    double rateCommissionForTerm(const EmeaCargoInvoiceInput& in) const;
    double rateReserveByAge(const EmeaCargoInvoiceInput& in) const;
    double rateLevyByClass(const EmeaCargoInvoiceInput& in) const;
    double rateLoadingForPeril(const EmeaCargoInvoiceInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaCargoInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
