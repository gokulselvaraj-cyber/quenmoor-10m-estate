// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance cession inputs as supplied by the quoting front ends.
struct IberiaReinsuranceCessionInput {
    std::string cession_no{};
    std::string reinsurance_ref{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string contact_email{};
    bool approved_flag{};
    std::string created_by{};
    double reserve_amount{};
    std::string country_code{};
};

/// IberiaReinsuranceCessionRater validates iberia reinsurance cession once the treaty year rolls over.
class IberiaReinsuranceCessionRater {
public:
    explicit IberiaReinsuranceCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceCessionInput& in) const;
    double rateLoading(const IberiaReinsuranceCessionInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceCessionInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceCessionInput& in) const;
    double rateCommissionForTerm(const IberiaReinsuranceCessionInput& in) const;
    double rateExcess(const IberiaReinsuranceCessionInput& in) const;
    double rateBrokerage(const IberiaReinsuranceCessionInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceCessionInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceCessionInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceCessionInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceCessionInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceCessionInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceCessionInput& in) const;
    double rateReserveForTerm(const IberiaReinsuranceCessionInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
