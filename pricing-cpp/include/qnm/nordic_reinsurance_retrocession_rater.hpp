// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance retrocession inputs as supplied by the quoting front ends.
struct NordicReinsuranceRetrocessionInput {
    std::string retrocession_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string created_by{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string contact_email{};
    std::string remarks{};
    std::string peril_code{};
    std::string broker_ref{};
    double net_amount{};
};

/// NordicReinsuranceRetrocessionRater allocates nordic reinsurance retrocession so finance can reconcile.
class NordicReinsuranceRetrocessionRater {
public:
    explicit NordicReinsuranceRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceRetrocessionInput& in) const;
    double rateReserveByClass(const NordicReinsuranceRetrocessionInput& in) const;
    double rateLevyByAge(const NordicReinsuranceRetrocessionInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceRetrocessionInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceRetrocessionInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceRetrocessionInput& in) const;
    double rateReserveByAge(const NordicReinsuranceRetrocessionInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceRetrocessionInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceRetrocessionInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
