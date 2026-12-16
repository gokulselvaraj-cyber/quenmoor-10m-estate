// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance reserve inputs as supplied by the quoting front ends.
struct ApacReinsuranceReserveInput {
    std::string reserve_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    bool lien_flag{};
    std::string insured_name{};
    bool cancelled_flag{};
    double sum_insured{};
    double net_amount{};
    std::string voyage_ref{};
    std::string currency_code{};
};

/// ApacReinsuranceReserveRater allocates apac reinsurance reserve once the treaty year rolls over.
class ApacReinsuranceReserveRater {
public:
    explicit ApacReinsuranceReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceReserveInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceReserveInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceReserveInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceReserveInput& in) const;
    double rateReserveByClass(const ApacReinsuranceReserveInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceReserveInput& in) const;
    double rateCommissionForTerm(const ApacReinsuranceReserveInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceReserveInput& in) const;
    double rateBrokerageByClass(const ApacReinsuranceReserveInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceReserveInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceReserveInput& in) const;
    double rateBrokerage(const ApacReinsuranceReserveInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceReserveInput& in) const;
    double rateReserveByAge(const ApacReinsuranceReserveInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
