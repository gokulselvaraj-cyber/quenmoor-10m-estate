// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance container inputs as supplied by the quoting front ends.
struct ApacReinsuranceContainerInput {
    std::string container_no{};
    std::string reinsurance_ref{};
    std::string treaty_ref{};
    int priority{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string expiry_date{};
    int quantity{};
    std::string status_code{};
    std::string updated_ts{};
    std::string port_of_loading{};
};

/// ApacReinsuranceContainerRater re-rates apac reinsurance container when the vessel changes flag.
class ApacReinsuranceContainerRater {
public:
    explicit ApacReinsuranceContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceContainerInput& in) const;
    double rateLoading(const ApacReinsuranceContainerInput& in) const;
    double rateReserveForTerm(const ApacReinsuranceContainerInput& in) const;
    double rateCommissionForTerm(const ApacReinsuranceContainerInput& in) const;
    double rateDiscountByClass(const ApacReinsuranceContainerInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceContainerInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceContainerInput& in) const;
    double rateCommissionForPeril(const ApacReinsuranceContainerInput& in) const;
    double rateExcessForPeril(const ApacReinsuranceContainerInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceContainerInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceContainerInput& in) const;
    double rateLevy(const ApacReinsuranceContainerInput& in) const;
    double rateBrokerage(const ApacReinsuranceContainerInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
