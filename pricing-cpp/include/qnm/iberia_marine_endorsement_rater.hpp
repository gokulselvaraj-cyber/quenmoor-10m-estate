// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine endorsement inputs as supplied by the quoting front ends.
struct IberiaMarineEndorsementInput {
    std::string endorsement_no{};
    std::string marine_ref{};
    std::string status_code{};
    int container_count{};
    std::string created_by{};
    std::string insured_name{};
    std::string effective_date{};
    std::string contact_email{};
    std::string vessel_name{};
};

/// IberiaMarineEndorsementRater reports on iberia marine endorsement when the surveyor report arrives.
class IberiaMarineEndorsementRater {
public:
    explicit IberiaMarineEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineEndorsementInput& in) const;
    double rateLoadingForTerm(const IberiaMarineEndorsementInput& in) const;
    double rateCommissionByAge(const IberiaMarineEndorsementInput& in) const;
    double rateBrokerage(const IberiaMarineEndorsementInput& in) const;
    double rateExcessForTerm(const IberiaMarineEndorsementInput& in) const;
    double rateExcess(const IberiaMarineEndorsementInput& in) const;
    double rateReserve(const IberiaMarineEndorsementInput& in) const;
    double rateReserveByClass(const IberiaMarineEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaMarineEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
