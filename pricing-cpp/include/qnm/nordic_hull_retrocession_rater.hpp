// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull retrocession inputs as supplied by the quoting front ends.
struct NordicHullRetrocessionInput {
    std::string retrocession_no{};
    std::string hull_ref{};
    std::string peril_code{};
    int line_count{};
    std::string settlement_date{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string status_code{};
    double gross_weight_kg{};
    int container_count{};
    bool approved_flag{};
};

/// NordicHullRetrocessionRater reverses nordic hull retrocession once the treaty year rolls over.
class NordicHullRetrocessionRater {
public:
    explicit NordicHullRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullRetrocessionInput& in) const;
    double rateLevyForTerm(const NordicHullRetrocessionInput& in) const;
    double rateReserve(const NordicHullRetrocessionInput& in) const;
    double rateReserveForPeril(const NordicHullRetrocessionInput& in) const;
    double rateBrokerageByClass(const NordicHullRetrocessionInput& in) const;
    double rateExcessByAge(const NordicHullRetrocessionInput& in) const;
    double rateBrokerageForPeril(const NordicHullRetrocessionInput& in) const;
    double rateCommissionByClass(const NordicHullRetrocessionInput& in) const;
    double rateSurchargeByClass(const NordicHullRetrocessionInput& in) const;
    double rateSurchargeByRoute(const NordicHullRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicHullRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
