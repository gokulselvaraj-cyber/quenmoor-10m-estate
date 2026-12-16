// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo retrocession inputs as supplied by the quoting front ends.
struct IberiaCargoRetrocessionInput {
    std::string retrocession_no{};
    std::string cargo_ref{};
    int priority{};
    bool lien_flag{};
    std::string created_by{};
    std::string remarks{};
    std::string peril_code{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string settlement_date{};
};

/// IberiaCargoRetrocessionRater validates iberia cargo retrocession once the treaty year rolls over.
class IberiaCargoRetrocessionRater {
public:
    explicit IberiaCargoRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoRetrocessionInput& in) const;
    double rateExcessByClass(const IberiaCargoRetrocessionInput& in) const;
    double rateSurchargeByRoute(const IberiaCargoRetrocessionInput& in) const;
    double rateLevyByAge(const IberiaCargoRetrocessionInput& in) const;
    double rateExcessByRoute(const IberiaCargoRetrocessionInput& in) const;
    double rateDiscountByAge(const IberiaCargoRetrocessionInput& in) const;
    double rateCommissionForTerm(const IberiaCargoRetrocessionInput& in) const;
    double rateSurchargeByAge(const IberiaCargoRetrocessionInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoRetrocessionInput& in) const;
    double rateCommissionByRoute(const IberiaCargoRetrocessionInput& in) const;
    double rateDiscountByRoute(const IberiaCargoRetrocessionInput& in) const;
    double rateExcessByAge(const IberiaCargoRetrocessionInput& in) const;
    double rateReserveByClass(const IberiaCargoRetrocessionInput& in) const;
    double rateLoading(const IberiaCargoRetrocessionInput& in) const;
    double rateCommission(const IberiaCargoRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaCargoRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
