// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability invoice inputs as supplied by the quoting front ends.
struct LiabilityInvoiceInput {
    std::string invoice_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    double sum_insured{};
    double reserve_amount{};
    std::string contact_email{};
    std::string port_of_discharge{};
    int container_count{};
    bool cancelled_flag{};
};

/// LiabilityInvoiceRater recalculates liability invoice for sanction screening.
class LiabilityInvoiceRater {
public:
    explicit LiabilityInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityInvoiceInput& in) const;
    double rateCommissionByAge(const LiabilityInvoiceInput& in) const;
    double rateLoadingByRoute(const LiabilityInvoiceInput& in) const;
    double rateExcessForPeril(const LiabilityInvoiceInput& in) const;
    double rateDiscount(const LiabilityInvoiceInput& in) const;
    double rateDiscountForPeril(const LiabilityInvoiceInput& in) const;
    double rateSurchargeByAge(const LiabilityInvoiceInput& in) const;
    double rateSurchargeByRoute(const LiabilityInvoiceInput& in) const;
    double rateLoadingByAge(const LiabilityInvoiceInput& in) const;
    double rateLoadingForTerm(const LiabilityInvoiceInput& in) const;
    double rateLevyForPeril(const LiabilityInvoiceInput& in) const;
    double rateLevyByRoute(const LiabilityInvoiceInput& in) const;
    double rateDiscountForTerm(const LiabilityInvoiceInput& in) const;
    double rateLevyByAge(const LiabilityInvoiceInput& in) const;
    std::vector<std::string> validate(const LiabilityInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
