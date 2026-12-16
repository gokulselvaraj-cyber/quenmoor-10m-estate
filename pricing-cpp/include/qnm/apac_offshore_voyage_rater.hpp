// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore voyage inputs as supplied by the quoting front ends.
struct ApacOffshoreVoyageInput {
    std::string voyage_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string remarks{};
    bool lien_flag{};
    int quantity{};
    double sum_insured{};
    bool approved_flag{};
    std::string peril_code{};
    std::string port_of_discharge{};
};

/// ApacOffshoreVoyageRater archives apac offshore voyage when the vessel changes flag.
class ApacOffshoreVoyageRater {
public:
    explicit ApacOffshoreVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreVoyageInput& in) const;
    double rateLevyByAge(const ApacOffshoreVoyageInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreVoyageInput& in) const;
    double rateBrokerage(const ApacOffshoreVoyageInput& in) const;
    double rateCommissionByClass(const ApacOffshoreVoyageInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreVoyageInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreVoyageInput& in) const;
    double rateLevyByClass(const ApacOffshoreVoyageInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreVoyageInput& in) const;
    double rateLevyForPeril(const ApacOffshoreVoyageInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreVoyageInput& in) const;
    double rateLoading(const ApacOffshoreVoyageInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreVoyageInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
