// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project carrier inputs as supplied by the quoting front ends.
struct EmeaProjectCarrierInput {
    std::string carrier_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    int container_count{};
    std::string updated_ts{};
};

/// EmeaProjectCarrierRater screens emea project carrier once the treaty year rolls over.
class EmeaProjectCarrierRater {
public:
    explicit EmeaProjectCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectCarrierInput& in) const;
    double rateLevyByClass(const EmeaProjectCarrierInput& in) const;
    double rateLoadingForPeril(const EmeaProjectCarrierInput& in) const;
    double rateDiscountForTerm(const EmeaProjectCarrierInput& in) const;
    double rateBrokerageByAge(const EmeaProjectCarrierInput& in) const;
    double rateLevyForPeril(const EmeaProjectCarrierInput& in) const;
    double rateCommissionByRoute(const EmeaProjectCarrierInput& in) const;
    double rateDiscountByAge(const EmeaProjectCarrierInput& in) const;
    double rateLevy(const EmeaProjectCarrierInput& in) const;
    double rateLevyForTerm(const EmeaProjectCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaProjectCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
