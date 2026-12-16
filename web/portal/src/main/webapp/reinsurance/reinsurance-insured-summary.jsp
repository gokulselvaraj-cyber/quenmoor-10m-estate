<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-insured-summary: reinsurance insured for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Insured" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-insured">
  <h1>Reinsurance Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Reinsurance ref</th>
      <th>Net amount</th>
      <th>Surveyor ref</th>
      <th>Settlement date</th>
      <th>Contact email</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${reinsuranceInsured.insuredNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceInsured.insuredNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-insured.insured-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(reinsuranceInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:if test="${reinsuranceInsured.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(reinsuranceInsured.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${reinsuranceInsured.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-insured.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(reinsuranceInsured.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${reinsuranceInsured.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-insured.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInsured.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-insured.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceInsured.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceInsured.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsuranceInsured.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-insured.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceInsured.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInsured.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceInsured.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(reinsuranceInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(reinsuranceInsured.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(reinsuranceInsured.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${reinsuranceInsured.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-insured.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceInsured.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(reinsuranceInsured.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceInsured.ratePct == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInsured.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceInsured.approvedFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInsured.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceInsured.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-insured.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInsured.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-insured.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceInsured.settlementDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInsured.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceInsured.surveyorRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInsured.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceInsured.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-insured.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInsured.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-insured.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInsured.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-insured.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInsured.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-insured.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInsured.insuredNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceInsured.insuredNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceInsured.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-insured.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceInsured.contactEmail == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInsured.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceInsured.ratePct == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInsured.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceInsured.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-insured.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInsured.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-insured.remarks.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
