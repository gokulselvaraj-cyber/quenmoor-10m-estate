// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull voyage inputs as supplied by the quoting front ends.
struct GulfHullVoyageInput {
    std::string voyage_no{};
    std::string hull_ref{};
    int container_count{};
    bool cancelled_flag{};
    std::string effective_date{};
    double tax_amount{};
    double gross_amount{};
    int line_count{};
    std::string cargo_class{};
};

/// GulfHullVoyageRater posts gulf hull voyage when the vessel changes flag.
class GulfHullVoyageRater {
public:
    explicit GulfHullVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullVoyageInput& in) const;
    double rateSurchargeByAge(const GulfHullVoyageInput& in) const;
    double rateBrokerageForTerm(const GulfHullVoyageInput& in) const;
    double rateBrokerage(const GulfHullVoyageInput& in) const;
    double rateExcessByAge(const GulfHullVoyageInput& in) const;
    double rateCommissionByClass(const GulfHullVoyageInput& in) const;
    double rateLoading(const GulfHullVoyageInput& in) const;
    double rateReserveForPeril(const GulfHullVoyageInput& in) const;
    double rateCommissionByAge(const GulfHullVoyageInput& in) const;
    double rateSurcharge(const GulfHullVoyageInput& in) const;
    double rateExcessForTerm(const GulfHullVoyageInput& in) const;
    double rateExcessByClass(const GulfHullVoyageInput& in) const;
    std::vector<std::string> validate(const GulfHullVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
