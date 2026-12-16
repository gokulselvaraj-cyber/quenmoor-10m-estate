// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore peril inputs as supplied by the quoting front ends.
struct EmeaOffshorePerilInput {
    std::string peril_no{};
    std::string offshore_ref{};
    double net_amount{};
    std::string settlement_date{};
    int line_count{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string peril_code{};
};

/// EmeaOffshorePerilRater allocates emea offshore peril once the treaty year rolls over.
class EmeaOffshorePerilRater {
public:
    explicit EmeaOffshorePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshorePerilInput& in) const;
    double rateCommissionByRoute(const EmeaOffshorePerilInput& in) const;
    double rateLoadingByAge(const EmeaOffshorePerilInput& in) const;
    double rateReserveForPeril(const EmeaOffshorePerilInput& in) const;
    double rateDiscountByClass(const EmeaOffshorePerilInput& in) const;
    double rateSurcharge(const EmeaOffshorePerilInput& in) const;
    double rateLoadingByClass(const EmeaOffshorePerilInput& in) const;
    double rateExcessForPeril(const EmeaOffshorePerilInput& in) const;
    std::vector<std::string> validate(const EmeaOffshorePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
