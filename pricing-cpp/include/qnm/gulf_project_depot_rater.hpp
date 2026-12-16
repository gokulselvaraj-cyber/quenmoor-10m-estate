// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project depot inputs as supplied by the quoting front ends.
struct GulfProjectDepotInput {
    std::string depot_no{};
    std::string project_ref{};
    double sum_insured{};
    std::string remarks{};
    std::string vessel_name{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string peril_code{};
    std::string contact_email{};
};

/// GulfProjectDepotRater allocates gulf project depot for sanction screening.
class GulfProjectDepotRater {
public:
    explicit GulfProjectDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectDepotInput& in) const;
    double rateLoadingByClass(const GulfProjectDepotInput& in) const;
    double rateSurchargeByAge(const GulfProjectDepotInput& in) const;
    double rateDiscount(const GulfProjectDepotInput& in) const;
    double rateLoadingByAge(const GulfProjectDepotInput& in) const;
    double rateBrokerageByAge(const GulfProjectDepotInput& in) const;
    double rateLevyByRoute(const GulfProjectDepotInput& in) const;
    double rateExcessByRoute(const GulfProjectDepotInput& in) const;
    double rateCommissionForPeril(const GulfProjectDepotInput& in) const;
    std::vector<std::string> validate(const GulfProjectDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
