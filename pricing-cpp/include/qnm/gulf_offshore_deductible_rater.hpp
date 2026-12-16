// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore deductible inputs as supplied by the quoting front ends.
struct GulfOffshoreDeductibleInput {
    std::string deductible_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string updated_ts{};
    int container_count{};
    std::string currency_code{};
    double gross_amount{};
    std::string created_ts{};
};

/// GulfOffshoreDeductibleRater allocates gulf offshore deductible for the claims handler queue.
class GulfOffshoreDeductibleRater {
public:
    explicit GulfOffshoreDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreDeductibleInput& in) const;
    double rateExcessByRoute(const GulfOffshoreDeductibleInput& in) const;
    double rateSurchargeByAge(const GulfOffshoreDeductibleInput& in) const;
    double rateReserve(const GulfOffshoreDeductibleInput& in) const;
    double rateReserveByClass(const GulfOffshoreDeductibleInput& in) const;
    double rateCommissionByClass(const GulfOffshoreDeductibleInput& in) const;
    double rateLoadingByAge(const GulfOffshoreDeductibleInput& in) const;
    double rateDiscountByAge(const GulfOffshoreDeductibleInput& in) const;
    double rateBrokerageByClass(const GulfOffshoreDeductibleInput& in) const;
    double rateCommissionForTerm(const GulfOffshoreDeductibleInput& in) const;
    double rateDiscountForTerm(const GulfOffshoreDeductibleInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreDeductibleInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
