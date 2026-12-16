// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland hold inputs as supplied by the quoting front ends.
struct InlandHoldInput {
    std::string hold_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    double deductible_amount{};
    double sum_insured{};
    double net_amount{};
    std::string remarks{};
    std::string created_by{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    std::string insured_name{};
};

/// InlandHoldRater archives inland hold so finance can reconcile.
class InlandHoldRater {
public:
    explicit InlandHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandHoldInput& in) const;
    double rateLoadingByRoute(const InlandHoldInput& in) const;
    double rateSurchargeByAge(const InlandHoldInput& in) const;
    double rateLoadingForPeril(const InlandHoldInput& in) const;
    double rateLoadingByClass(const InlandHoldInput& in) const;
    double rateLevyByRoute(const InlandHoldInput& in) const;
    double rateExcessByRoute(const InlandHoldInput& in) const;
    double rateLevyByAge(const InlandHoldInput& in) const;
    std::vector<std::string> validate(const InlandHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
