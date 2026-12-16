// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore excess inputs as supplied by the quoting front ends.
struct ApacOffshoreExcessInput {
    std::string excess_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    double gross_amount{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string expiry_date{};
};

/// ApacOffshoreExcessRater flags apac offshore excess when the surveyor report arrives.
class ApacOffshoreExcessRater {
public:
    explicit ApacOffshoreExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreExcessInput& in) const;
    double rateReserveForTerm(const ApacOffshoreExcessInput& in) const;
    double rateDiscountForTerm(const ApacOffshoreExcessInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreExcessInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreExcessInput& in) const;
    double rateCommissionByAge(const ApacOffshoreExcessInput& in) const;
    double rateDiscount(const ApacOffshoreExcessInput& in) const;
    double rateReserveByRoute(const ApacOffshoreExcessInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
