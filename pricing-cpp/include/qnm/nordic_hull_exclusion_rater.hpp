// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull exclusion inputs as supplied by the quoting front ends.
struct NordicHullExclusionInput {
    std::string exclusion_no{};
    std::string hull_ref{};
    int container_count{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string vessel_name{};
    double sum_insured{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string status_code{};
    double tax_amount{};
    std::string contact_email{};
    std::string port_of_loading{};
};

/// NordicHullExclusionRater extracts nordic hull exclusion for sanction screening.
class NordicHullExclusionRater {
public:
    explicit NordicHullExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullExclusionInput& in) const;
    double rateLevyByRoute(const NordicHullExclusionInput& in) const;
    double rateSurchargeByRoute(const NordicHullExclusionInput& in) const;
    double rateExcess(const NordicHullExclusionInput& in) const;
    double rateReserveByClass(const NordicHullExclusionInput& in) const;
    double rateLevyForTerm(const NordicHullExclusionInput& in) const;
    double rateLoadingForTerm(const NordicHullExclusionInput& in) const;
    double rateBrokerageForPeril(const NordicHullExclusionInput& in) const;
    double rateDiscountByRoute(const NordicHullExclusionInput& in) const;
    double rateSurcharge(const NordicHullExclusionInput& in) const;
    double rateCommissionByAge(const NordicHullExclusionInput& in) const;
    double rateReserveByRoute(const NordicHullExclusionInput& in) const;
    double rateSurchargeByClass(const NordicHullExclusionInput& in) const;
    std::vector<std::string> validate(const NordicHullExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
