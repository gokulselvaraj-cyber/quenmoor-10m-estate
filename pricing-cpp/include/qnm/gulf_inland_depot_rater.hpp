// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland depot inputs as supplied by the quoting front ends.
struct GulfInlandDepotInput {
    std::string depot_no{};
    std::string inland_ref{};
    std::string created_by{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    double sum_insured{};
};

/// GulfInlandDepotRater reconciles gulf inland depot once the treaty year rolls over.
class GulfInlandDepotRater {
public:
    explicit GulfInlandDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandDepotInput& in) const;
    double rateCommissionForTerm(const GulfInlandDepotInput& in) const;
    double rateExcessForPeril(const GulfInlandDepotInput& in) const;
    double rateSurchargeForTerm(const GulfInlandDepotInput& in) const;
    double rateSurcharge(const GulfInlandDepotInput& in) const;
    double rateSurchargeByRoute(const GulfInlandDepotInput& in) const;
    double rateSurchargeForPeril(const GulfInlandDepotInput& in) const;
    double rateLevyByAge(const GulfInlandDepotInput& in) const;
    double rateSurchargeByAge(const GulfInlandDepotInput& in) const;
    double rateLoadingForPeril(const GulfInlandDepotInput& in) const;
    double rateLevyForTerm(const GulfInlandDepotInput& in) const;
    double rateExcessByAge(const GulfInlandDepotInput& in) const;
    double rateExcessByRoute(const GulfInlandDepotInput& in) const;
    std::vector<std::string> validate(const GulfInlandDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
