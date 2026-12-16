// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore cancellation inputs as supplied by the quoting front ends.
struct NordicOffshoreCancellationInput {
    std::string cancellation_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    int quantity{};
    double reserve_amount{};
    std::string peril_code{};
    double tax_amount{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string currency_code{};
};

/// NordicOffshoreCancellationRater extracts nordic offshore cancellation for the nightly close.
class NordicOffshoreCancellationRater {
public:
    explicit NordicOffshoreCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreCancellationInput& in) const;
    double rateBrokerageByClass(const NordicOffshoreCancellationInput& in) const;
    double rateExcessByClass(const NordicOffshoreCancellationInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreCancellationInput& in) const;
    double rateReserveByAge(const NordicOffshoreCancellationInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
