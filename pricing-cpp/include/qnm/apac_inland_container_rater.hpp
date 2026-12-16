// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland container inputs as supplied by the quoting front ends.
struct ApacInlandContainerInput {
    std::string container_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string vessel_name{};
    double tax_amount{};
    std::string peril_code{};
    double sum_insured{};
    bool cancelled_flag{};
    double net_amount{};
    double reserve_amount{};
};

/// ApacInlandContainerRater extracts apac inland container when the vessel changes flag.
class ApacInlandContainerRater {
public:
    explicit ApacInlandContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandContainerInput& in) const;
    double rateLevy(const ApacInlandContainerInput& in) const;
    double rateExcessByRoute(const ApacInlandContainerInput& in) const;
    double rateExcessForTerm(const ApacInlandContainerInput& in) const;
    double rateReserve(const ApacInlandContainerInput& in) const;
    double rateCommissionForTerm(const ApacInlandContainerInput& in) const;
    double rateBrokerageForPeril(const ApacInlandContainerInput& in) const;
    double rateSurcharge(const ApacInlandContainerInput& in) const;
    double rateSurchargeByRoute(const ApacInlandContainerInput& in) const;
    double rateLoadingByClass(const ApacInlandContainerInput& in) const;
    double rateLoading(const ApacInlandContainerInput& in) const;
    double rateBrokerageForTerm(const ApacInlandContainerInput& in) const;
    std::vector<std::string> validate(const ApacInlandContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
