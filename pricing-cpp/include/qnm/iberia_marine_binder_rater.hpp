// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine binder inputs as supplied by the quoting front ends.
struct IberiaMarineBinderInput {
    std::string binder_no{};
    std::string marine_ref{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string remarks{};
    int quantity{};
    std::string port_of_loading{};
    bool approved_flag{};
    std::string port_of_discharge{};
    int line_count{};
};

/// IberiaMarineBinderRater loads iberia marine binder for sanction screening.
class IberiaMarineBinderRater {
public:
    explicit IberiaMarineBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineBinderInput& in) const;
    double rateLevyForPeril(const IberiaMarineBinderInput& in) const;
    double rateBrokerageForTerm(const IberiaMarineBinderInput& in) const;
    double rateReserve(const IberiaMarineBinderInput& in) const;
    double rateSurchargeByClass(const IberiaMarineBinderInput& in) const;
    double rateSurchargeForTerm(const IberiaMarineBinderInput& in) const;
    double rateDiscountByAge(const IberiaMarineBinderInput& in) const;
    double rateLevyByRoute(const IberiaMarineBinderInput& in) const;
    double rateExcessByClass(const IberiaMarineBinderInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineBinderInput& in) const;
    std::vector<std::string> validate(const IberiaMarineBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
