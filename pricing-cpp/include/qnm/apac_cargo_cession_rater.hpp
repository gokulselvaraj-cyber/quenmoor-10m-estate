// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo cession inputs as supplied by the quoting front ends.
struct ApacCargoCessionInput {
    std::string cession_no{};
    std::string cargo_ref{};
    int quantity{};
    double gross_weight_kg{};
    std::string contact_email{};
    bool lien_flag{};
    int container_count{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string cargo_class{};
    std::string status_code{};
    double deductible_amount{};
    double gross_amount{};
};

/// ApacCargoCessionRater enriches apac cargo cession for the monthly bordereau.
class ApacCargoCessionRater {
public:
    explicit ApacCargoCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoCessionInput& in) const;
    double rateSurchargeByClass(const ApacCargoCessionInput& in) const;
    double rateBrokerage(const ApacCargoCessionInput& in) const;
    double rateLevyByAge(const ApacCargoCessionInput& in) const;
    double rateLevyByClass(const ApacCargoCessionInput& in) const;
    double rateLevy(const ApacCargoCessionInput& in) const;
    double rateDiscount(const ApacCargoCessionInput& in) const;
    double rateReserveForTerm(const ApacCargoCessionInput& in) const;
    double rateReserve(const ApacCargoCessionInput& in) const;
    double rateExcessByClass(const ApacCargoCessionInput& in) const;
    double rateReserveForPeril(const ApacCargoCessionInput& in) const;
    double rateLevyForTerm(const ApacCargoCessionInput& in) const;
    double rateBrokerageByAge(const ApacCargoCessionInput& in) const;
    std::vector<std::string> validate(const ApacCargoCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
