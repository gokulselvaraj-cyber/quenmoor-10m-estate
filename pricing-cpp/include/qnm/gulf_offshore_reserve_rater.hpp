// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore reserve inputs as supplied by the quoting front ends.
struct GulfOffshoreReserveInput {
    std::string reserve_no{};
    std::string offshore_ref{};
    int quantity{};
    int container_count{};
    double gross_amount{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string insured_name{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string treaty_ref{};
};

/// GulfOffshoreReserveRater extracts gulf offshore reserve for the quarter-end accrual.
class GulfOffshoreReserveRater {
public:
    explicit GulfOffshoreReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreReserveInput& in) const;
    double rateBrokerageForPeril(const GulfOffshoreReserveInput& in) const;
    double rateDiscountByAge(const GulfOffshoreReserveInput& in) const;
    double rateExcessForTerm(const GulfOffshoreReserveInput& in) const;
    double rateSurchargeForPeril(const GulfOffshoreReserveInput& in) const;
    double rateLoadingByClass(const GulfOffshoreReserveInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
