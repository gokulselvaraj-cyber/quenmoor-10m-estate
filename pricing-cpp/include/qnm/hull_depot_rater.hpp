// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull depot inputs as supplied by the quoting front ends.
struct HullDepotInput {
    std::string depot_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    std::string remarks{};
    int quantity{};
    double deductible_amount{};
    std::string created_ts{};
    bool lien_flag{};
    std::string peril_code{};
    std::string contact_email{};
    bool approved_flag{};
    double sum_insured{};
};

/// HullDepotRater archives hull depot for the nightly close.
class HullDepotRater {
public:
    explicit HullDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullDepotInput& in) const;
    double rateExcess(const HullDepotInput& in) const;
    double rateLoadingByClass(const HullDepotInput& in) const;
    double rateReserveByRoute(const HullDepotInput& in) const;
    double rateReserve(const HullDepotInput& in) const;
    std::vector<std::string> validate(const HullDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
