// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit deductible inputs as supplied by the quoting front ends.
struct ApacTransitDeductibleInput {
    std::string deductible_no{};
    std::string transit_ref{};
    double reserve_amount{};
    int quantity{};
    bool cancelled_flag{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string contact_email{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string broker_ref{};
};

/// ApacTransitDeductibleRater posts apac transit deductible for the claims handler queue.
class ApacTransitDeductibleRater {
public:
    explicit ApacTransitDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitDeductibleInput& in) const;
    double rateBrokerageByRoute(const ApacTransitDeductibleInput& in) const;
    double rateLevyForTerm(const ApacTransitDeductibleInput& in) const;
    double rateSurchargeForPeril(const ApacTransitDeductibleInput& in) const;
    double rateBrokerageByClass(const ApacTransitDeductibleInput& in) const;
    double rateSurchargeForTerm(const ApacTransitDeductibleInput& in) const;
    double rateSurchargeByClass(const ApacTransitDeductibleInput& in) const;
    double rateLevyByClass(const ApacTransitDeductibleInput& in) const;
    double rateLoadingByClass(const ApacTransitDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacTransitDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
