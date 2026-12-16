<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-renewal-list: emea marine renewal after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Renewal" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-renewal">
  <h1>Emea Marine Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Marine ref</th>
      <th>Priority</th>
      <th>Updated ts</th>
      <th>Settlement date</th>
      <th>Line count</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaMarineRenewal.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-renewal.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineRenewal.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRenewal.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineRenewal.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-renewal.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRenewal.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-renewal.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaMarineRenewal.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineRenewal.updatedTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRenewal.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineRenewal.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRenewal.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaMarineRenewal.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaMarineRenewal.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${emeaMarineRenewal.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-renewal.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaMarineRenewal.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaMarineRenewal.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-renewal.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineRenewal.treatyRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRenewal.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineRenewal.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-renewal.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineRenewal.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRenewal.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineRenewal.updatedTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRenewal.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineRenewal.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-renewal.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRenewal.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-renewal.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineRenewal.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRenewal.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineRenewal.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-renewal.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaMarineRenewal.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(emeaMarineRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaMarineRenewal.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${emeaMarineRenewal.renewalNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaMarineRenewal.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${emeaMarineRenewal.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-renewal.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRenewal.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-renewal.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineRenewal.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRenewal.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineRenewal.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-renewal.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRenewal.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-renewal.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineRenewal.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-renewal.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(emeaMarineRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaMarineRenewal.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineRenewal.surveyorRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineRenewal.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineRenewal.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-renewal.reserve-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
