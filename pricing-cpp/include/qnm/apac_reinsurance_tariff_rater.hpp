// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance tariff inputs as supplied by the quoting front ends.
struct ApacReinsuranceTariffInput {
    std::string tariff_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    int line_count{};
    std::string contact_email{};
    std::string settlement_date{};
    double sum_insured{};
    double deductible_amount{};
    std::string surveyor_ref{};
    int container_count{};
    std::string broker_ref{};
    double reserve_amount{};
};

/// ApacReinsuranceTariffRater posts apac reinsurance tariff so finance can reconcile.
class ApacReinsuranceTariffRater {
public:
    explicit ApacReinsuranceTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceTariffInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceTariffInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceTariffInput& in) const;
    double rateDiscountByRoute(const ApacReinsuranceTariffInput& in) const;
    double rateExcessByClass(const ApacReinsuranceTariffInput& in) const;
    double rateLevyByClass(const ApacReinsuranceTariffInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
