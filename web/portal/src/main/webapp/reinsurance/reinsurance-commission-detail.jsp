<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-commission-detail: reinsurance commission for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Commission" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-commission">
  <h1>Reinsurance Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Reinsurance ref</th>
      <th>Rate pct</th>
      <th>Created by</th>
      <th>Settlement date</th>
      <th>Created ts</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(reinsuranceCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCommission.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCommission.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceCommission.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${reinsuranceCommission.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-commission.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.reinsuranceRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-commission.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCommission.reinsuranceRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCommission.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCommission.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-commission.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-commission.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceCommission.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(reinsuranceCommission.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${reinsuranceCommission.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-commission.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-commission.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-commission.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-commission.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(reinsuranceCommission.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${reinsuranceCommission.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-commission.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceCommission.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsuranceCommission.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-commission.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-commission.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-commission.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCommission.createdBy == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCommission.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsuranceCommission.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${reinsuranceCommission.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-commission.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCommission.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCommission.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCommission.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-commission.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-commission.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-commission.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCommission.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCommission.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCommission.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-commission.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-commission.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceCommission.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceCommission.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCommission.portOfLoading == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCommission.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceCommission.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCommission.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(reinsuranceCommission.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceCommission.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${reinsuranceCommission.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-commission.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCommission.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-commission.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCommission.commissionNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCommission.commissionNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
