// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance excess inputs as supplied by the quoting front ends.
struct NordicReinsuranceExcessInput {
    std::string excess_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string peril_code{};
    double net_amount{};
    std::string created_ts{};
    bool lien_flag{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string contact_email{};
    int container_count{};
    std::string treaty_ref{};
};

/// NordicReinsuranceExcessRater allocates nordic reinsurance excess for the monthly bordereau.
class NordicReinsuranceExcessRater {
public:
    explicit NordicReinsuranceExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceExcessInput& in) const;
    double rateLoading(const NordicReinsuranceExcessInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceExcessInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceExcessInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceExcessInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceExcessInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceExcessInput& in) const;
    double rateExcessForTerm(const NordicReinsuranceExcessInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceExcessInput& in) const;
    double rateBrokerage(const NordicReinsuranceExcessInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceExcessInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceExcessInput& in) const;
    double rateCommission(const NordicReinsuranceExcessInput& in) const;
    double rateLevyByClass(const NordicReinsuranceExcessInput& in) const;
    double rateDiscount(const NordicReinsuranceExcessInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
