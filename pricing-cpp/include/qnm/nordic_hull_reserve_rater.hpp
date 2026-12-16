// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull reserve inputs as supplied by the quoting front ends.
struct NordicHullReserveInput {
    std::string reserve_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string port_of_loading{};
    int line_count{};
    std::string treaty_ref{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string contact_email{};
    std::string updated_ts{};
};

/// NordicHullReserveRater reverses nordic hull reserve for the claims handler queue.
class NordicHullReserveRater {
public:
    explicit NordicHullReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullReserveInput& in) const;
    double rateExcess(const NordicHullReserveInput& in) const;
    double rateExcessForTerm(const NordicHullReserveInput& in) const;
    double rateExcessByClass(const NordicHullReserveInput& in) const;
    double rateLevy(const NordicHullReserveInput& in) const;
    double rateLoadingForPeril(const NordicHullReserveInput& in) const;
    double rateLevyForTerm(const NordicHullReserveInput& in) const;
    double rateSurchargeByAge(const NordicHullReserveInput& in) const;
    double rateLevyByClass(const NordicHullReserveInput& in) const;
    double rateDiscountByAge(const NordicHullReserveInput& in) const;
    std::vector<std::string> validate(const NordicHullReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
