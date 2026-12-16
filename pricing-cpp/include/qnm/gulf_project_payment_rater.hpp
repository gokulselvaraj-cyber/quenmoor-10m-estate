// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project payment inputs as supplied by the quoting front ends.
struct GulfProjectPaymentInput {
    std::string payment_no{};
    std::string project_ref{};
    std::string expiry_date{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string contact_email{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string remarks{};
    double net_amount{};
    std::string effective_date{};
};

/// GulfProjectPaymentRater allocates gulf project payment for the monthly bordereau.
class GulfProjectPaymentRater {
public:
    explicit GulfProjectPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectPaymentInput& in) const;
    double rateBrokerage(const GulfProjectPaymentInput& in) const;
    double rateCommissionByClass(const GulfProjectPaymentInput& in) const;
    double rateLoadingByAge(const GulfProjectPaymentInput& in) const;
    double rateBrokerageForPeril(const GulfProjectPaymentInput& in) const;
    std::vector<std::string> validate(const GulfProjectPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
