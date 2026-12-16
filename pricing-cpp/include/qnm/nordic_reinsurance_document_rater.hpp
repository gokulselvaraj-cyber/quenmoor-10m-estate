// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance document inputs as supplied by the quoting front ends.
struct NordicReinsuranceDocumentInput {
    std::string document_no{};
    std::string reinsurance_ref{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string treaty_ref{};
    double gross_amount{};
    bool approved_flag{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// NordicReinsuranceDocumentRater loads nordic reinsurance document for the claims handler queue.
class NordicReinsuranceDocumentRater {
public:
    explicit NordicReinsuranceDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceDocumentInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceDocumentInput& in) const;
    double rateExcessByAge(const NordicReinsuranceDocumentInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceDocumentInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceDocumentInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceDocumentInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceDocumentInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceDocumentInput& in) const;
    double rateCommissionByRoute(const NordicReinsuranceDocumentInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceDocumentInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceDocumentInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
