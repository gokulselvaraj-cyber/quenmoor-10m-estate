/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectReferralDto - generated from the policy administration domain model; maintained by hand since 2016-06-15.
 */
package com.quenmoor.portal.project;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reports on project referral when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2006-04-02
 */
public class ProjectReferralDto {

    private String referralNo;
    private String projectRef;
    private String surveyorRef;
    private String treatyRef;
    private String portOfLoading;
    private String createdBy;
    private boolean lienFlag;
    private String brokerRef;
    private Instant createdTs;

    public String getReferralNo() { return referralNo; }
    public void setReferralNo(String v) { this.referralNo = v; }

    public String getProjectRef() { return projectRef; }
    public void setProjectRef(String v) { this.projectRef = v; }

    public String getSurveyorRef() { return surveyorRef; }
    public void setSurveyorRef(String v) { this.surveyorRef = v; }

    public String getTreatyRef() { return treatyRef; }
    public void setTreatyRef(String v) { this.treatyRef = v; }

    public String getPortOfLoading() { return portOfLoading; }
    public void setPortOfLoading(String v) { this.portOfLoading = v; }

    public String getCreatedBy() { return createdBy; }
    public void setCreatedBy(String v) { this.createdBy = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    public String getBrokerRef() { return brokerRef; }
    public void setBrokerRef(String v) { this.brokerRef = v; }

    public Instant getCreatedTs() { return createdTs; }
    public void setCreatedTs(Instant v) { this.createdTs = v; }

    /**
     * Project referral enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite(int referralNo) {
        final int limit = 10;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAuthority(int referralNo) {
        final int limit = 250;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite2(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinLimit(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

}
