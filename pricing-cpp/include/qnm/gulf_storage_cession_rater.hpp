// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage cession inputs as supplied by the quoting front ends.
struct GulfStorageCessionInput {
    std::string cession_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string broker_ref{};
    int line_count{};
    std::string effective_date{};
    bool lien_flag{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string surveyor_ref{};
    int priority{};
};

/// GulfStorageCessionRater reports on gulf storage cession once the treaty year rolls over.
class GulfStorageCessionRater {
public:
    explicit GulfStorageCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageCessionInput& in) const;
    double rateLevyByAge(const GulfStorageCessionInput& in) const;
    double rateCommissionByAge(const GulfStorageCessionInput& in) const;
    double rateExcess(const GulfStorageCessionInput& in) const;
    double rateBrokerageForPeril(const GulfStorageCessionInput& in) const;
    double rateDiscountByClass(const GulfStorageCessionInput& in) const;
    double rateSurchargeByRoute(const GulfStorageCessionInput& in) const;
    double rateReserveForTerm(const GulfStorageCessionInput& in) const;
    double rateReserve(const GulfStorageCessionInput& in) const;
    double rateReserveByAge(const GulfStorageCessionInput& in) const;
    double rateLevy(const GulfStorageCessionInput& in) const;
    std::vector<std::string> validate(const GulfStorageCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
