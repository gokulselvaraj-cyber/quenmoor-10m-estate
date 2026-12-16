// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance carrier inputs as supplied by the quoting front ends.
struct ApacReinsuranceCarrierInput {
    std::string carrier_no{};
    std::string reinsurance_ref{};
    std::string remarks{};
    bool approved_flag{};
    std::string status_code{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string insured_name{};
    double exposure_amount{};
};

/// ApacReinsuranceCarrierRater extracts apac reinsurance carrier for sanction screening.
class ApacReinsuranceCarrierRater {
public:
    explicit ApacReinsuranceCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceCarrierInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceCarrierInput& in) const;
    double rateDiscount(const ApacReinsuranceCarrierInput& in) const;
    double rateSurcharge(const ApacReinsuranceCarrierInput& in) const;
    double rateCommission(const ApacReinsuranceCarrierInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceCarrierInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceCarrierInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceCarrierInput& in) const;
    double rateDiscountByRoute(const ApacReinsuranceCarrierInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
