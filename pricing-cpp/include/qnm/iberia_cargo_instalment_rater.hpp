// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo instalment inputs as supplied by the quoting front ends.
struct IberiaCargoInstalmentInput {
    std::string instalment_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    int line_count{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string cargo_class{};
    bool lien_flag{};
    int container_count{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string vessel_name{};
};

/// IberiaCargoInstalmentRater enriches iberia cargo instalment before it reaches the ledger.
class IberiaCargoInstalmentRater {
public:
    explicit IberiaCargoInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoInstalmentInput& in) const;
    double rateExcessByRoute(const IberiaCargoInstalmentInput& in) const;
    double rateReserveByClass(const IberiaCargoInstalmentInput& in) const;
    double rateDiscount(const IberiaCargoInstalmentInput& in) const;
    double rateLevyForPeril(const IberiaCargoInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaCargoInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
