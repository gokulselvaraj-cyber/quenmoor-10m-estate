// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo depot inputs as supplied by the quoting front ends.
struct ApacCargoDepotInput {
    std::string depot_no{};
    std::string cargo_ref{};
    int quantity{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string contact_email{};
    std::string created_by{};
    std::string surveyor_ref{};
    double tax_amount{};
};

/// ApacCargoDepotRater validates apac cargo depot once the treaty year rolls over.
class ApacCargoDepotRater {
public:
    explicit ApacCargoDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoDepotInput& in) const;
    double rateReserveByClass(const ApacCargoDepotInput& in) const;
    double rateLoadingByRoute(const ApacCargoDepotInput& in) const;
    double rateLoadingByAge(const ApacCargoDepotInput& in) const;
    double rateSurcharge(const ApacCargoDepotInput& in) const;
    double rateCommissionByAge(const ApacCargoDepotInput& in) const;
    double rateSurchargeByRoute(const ApacCargoDepotInput& in) const;
    double rateSurchargeByClass(const ApacCargoDepotInput& in) const;
    std::vector<std::string> validate(const ApacCargoDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
