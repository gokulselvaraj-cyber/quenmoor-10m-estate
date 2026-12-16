// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine excess inputs as supplied by the quoting front ends.
struct ApacMarineExcessInput {
    std::string excess_no{};
    std::string marine_ref{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string effective_date{};
    double sum_insured{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string created_by{};
};

/// ApacMarineExcessRater reports on apac marine excess for the nightly close.
class ApacMarineExcessRater {
public:
    explicit ApacMarineExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineExcessInput& in) const;
    double rateDiscountForTerm(const ApacMarineExcessInput& in) const;
    double rateReserveByAge(const ApacMarineExcessInput& in) const;
    double rateBrokerage(const ApacMarineExcessInput& in) const;
    double rateLoadingForTerm(const ApacMarineExcessInput& in) const;
    double rateDiscount(const ApacMarineExcessInput& in) const;
    double rateSurchargeForPeril(const ApacMarineExcessInput& in) const;
    double rateLoading(const ApacMarineExcessInput& in) const;
    double rateExcessForPeril(const ApacMarineExcessInput& in) const;
    double rateLoadingByClass(const ApacMarineExcessInput& in) const;
    double rateSurchargeForTerm(const ApacMarineExcessInput& in) const;
    std::vector<std::string> validate(const ApacMarineExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
