// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit instalment inputs as supplied by the quoting front ends.
struct TransitInstalmentInput {
    std::string instalment_no{};
    std::string transit_ref{};
    int quantity{};
    double tax_amount{};
    std::string remarks{};
    int container_count{};
    int line_count{};
    std::string contact_email{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string peril_code{};
    int priority{};
    std::string settlement_date{};
};

/// TransitInstalmentRater approves transit instalment for the nightly close.
class TransitInstalmentRater {
public:
    explicit TransitInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitInstalmentInput& in) const;
    double rateSurchargeForPeril(const TransitInstalmentInput& in) const;
    double rateCommissionByRoute(const TransitInstalmentInput& in) const;
    double rateDiscountForPeril(const TransitInstalmentInput& in) const;
    double rateLoadingForTerm(const TransitInstalmentInput& in) const;
    double rateCommissionByClass(const TransitInstalmentInput& in) const;
    double rateExcessForTerm(const TransitInstalmentInput& in) const;
    double rateBrokerage(const TransitInstalmentInput& in) const;
    double rateLoadingByClass(const TransitInstalmentInput& in) const;
    double rateBrokerageByClass(const TransitInstalmentInput& in) const;
    double rateLevyForTerm(const TransitInstalmentInput& in) const;
    double rateBrokerageByRoute(const TransitInstalmentInput& in) const;
    std::vector<std::string> validate(const TransitInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
