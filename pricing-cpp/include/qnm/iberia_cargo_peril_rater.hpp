// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo peril inputs as supplied by the quoting front ends.
struct IberiaCargoPerilInput {
    std::string peril_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string broker_ref{};
    bool lien_flag{};
    int quantity{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
};

/// IberiaCargoPerilRater reverses iberia cargo peril for the claims handler queue.
class IberiaCargoPerilRater {
public:
    explicit IberiaCargoPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoPerilInput& in) const;
    double rateLevyByClass(const IberiaCargoPerilInput& in) const;
    double rateLoadingByAge(const IberiaCargoPerilInput& in) const;
    double rateReserveByAge(const IberiaCargoPerilInput& in) const;
    double rateLoadingForTerm(const IberiaCargoPerilInput& in) const;
    std::vector<std::string> validate(const IberiaCargoPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
