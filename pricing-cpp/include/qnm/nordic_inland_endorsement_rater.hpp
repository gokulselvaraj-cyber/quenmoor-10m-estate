// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland endorsement inputs as supplied by the quoting front ends.
struct NordicInlandEndorsementInput {
    std::string endorsement_no{};
    std::string inland_ref{};
    std::string vessel_name{};
    int quantity{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    double net_amount{};
    double sum_insured{};
    int line_count{};
    int container_count{};
    std::string contact_email{};
    std::string created_by{};
};

/// NordicInlandEndorsementRater reconciles nordic inland endorsement so finance can reconcile.
class NordicInlandEndorsementRater {
public:
    explicit NordicInlandEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandEndorsementInput& in) const;
    double rateLoadingForTerm(const NordicInlandEndorsementInput& in) const;
    double rateLevyForTerm(const NordicInlandEndorsementInput& in) const;
    double rateSurchargeForPeril(const NordicInlandEndorsementInput& in) const;
    double rateBrokerageByAge(const NordicInlandEndorsementInput& in) const;
    double rateSurchargeByClass(const NordicInlandEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicInlandEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
