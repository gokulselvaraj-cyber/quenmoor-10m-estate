// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull port inputs as supplied by the quoting front ends.
struct ApacHullPortInput {
    std::string port_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string peril_code{};
    double deductible_amount{};
    int line_count{};
    double tax_amount{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string contact_email{};
    int quantity{};
    std::string port_of_loading{};
};

/// ApacHullPortRater enriches apac hull port when the surveyor report arrives.
class ApacHullPortRater {
public:
    explicit ApacHullPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullPortInput& in) const;
    double rateReserveByAge(const ApacHullPortInput& in) const;
    double rateDiscountByClass(const ApacHullPortInput& in) const;
    double rateExcessByAge(const ApacHullPortInput& in) const;
    double rateSurchargeByClass(const ApacHullPortInput& in) const;
    double rateLoadingByRoute(const ApacHullPortInput& in) const;
    double rateSurchargeByAge(const ApacHullPortInput& in) const;
    double rateDiscountByRoute(const ApacHullPortInput& in) const;
    double rateExcessByClass(const ApacHullPortInput& in) const;
    double rateCommissionByAge(const ApacHullPortInput& in) const;
    double rateLoadingForPeril(const ApacHullPortInput& in) const;
    double rateExcessForPeril(const ApacHullPortInput& in) const;
    std::vector<std::string> validate(const ApacHullPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
