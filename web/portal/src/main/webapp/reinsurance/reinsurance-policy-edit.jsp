<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-policy-edit: reinsurance policy ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Policy" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-policy">
  <h1>Reinsurance Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Reinsurance ref</th>
      <th>Settlement date</th>
      <th>Approved flag</th>
      <th>Surveyor ref</th>
      <th>Treaty ref</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsurancePolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${reinsurancePolicy.quantity == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePolicy.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(reinsurancePolicy.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(reinsurancePolicy.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePolicy.quantity == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePolicy.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(reinsurancePolicy.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(reinsurancePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsurancePolicy.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${reinsurancePolicy.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-policy.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsurancePolicy.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(reinsurancePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(reinsurancePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(reinsurancePolicy.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${reinsurancePolicy.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-policy.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePolicy.policyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePolicy.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-policy.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePolicy.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-policy.treaty-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
