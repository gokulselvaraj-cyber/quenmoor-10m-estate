// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo statement inputs as supplied by the quoting front ends.
struct IberiaCargoStatementInput {
    std::string statement_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string contact_email{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string updated_ts{};
    double gross_amount{};
    double reserve_amount{};
    std::string vessel_name{};
    int priority{};
};

/// IberiaCargoStatementRater reconciles iberia cargo statement for the nightly close.
class IberiaCargoStatementRater {
public:
    explicit IberiaCargoStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoStatementInput& in) const;
    double rateReserve(const IberiaCargoStatementInput& in) const;
    double rateBrokerageByClass(const IberiaCargoStatementInput& in) const;
    double rateCommissionForTerm(const IberiaCargoStatementInput& in) const;
    double rateExcess(const IberiaCargoStatementInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoStatementInput& in) const;
    double rateDiscountForTerm(const IberiaCargoStatementInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoStatementInput& in) const;
    double rateDiscountByAge(const IberiaCargoStatementInput& in) const;
    double rateReserveByClass(const IberiaCargoStatementInput& in) const;
    double rateExcessByClass(const IberiaCargoStatementInput& in) const;
    double rateDiscount(const IberiaCargoStatementInput& in) const;
    double rateLoadingForPeril(const IberiaCargoStatementInput& in) const;
    std::vector<std::string> validate(const IberiaCargoStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
