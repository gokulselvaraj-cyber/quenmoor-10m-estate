// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland invoice inputs as supplied by the quoting front ends.
struct ApacInlandInvoiceInput {
    std::string invoice_no{};
    std::string inland_ref{};
    double gross_amount{};
    int quantity{};
    std::string cargo_class{};
    std::string treaty_ref{};
    int container_count{};
    int priority{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string created_ts{};
};

/// ApacInlandInvoiceRater flags apac inland invoice for the nightly close.
class ApacInlandInvoiceRater {
public:
    explicit ApacInlandInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandInvoiceInput& in) const;
    double rateLevyForTerm(const ApacInlandInvoiceInput& in) const;
    double rateDiscountByAge(const ApacInlandInvoiceInput& in) const;
    double rateCommissionByRoute(const ApacInlandInvoiceInput& in) const;
    double rateLoadingByClass(const ApacInlandInvoiceInput& in) const;
    double rateCommissionForPeril(const ApacInlandInvoiceInput& in) const;
    double rateExcessByClass(const ApacInlandInvoiceInput& in) const;
    double rateLevyByAge(const ApacInlandInvoiceInput& in) const;
    double rateExcessByAge(const ApacInlandInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacInlandInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
