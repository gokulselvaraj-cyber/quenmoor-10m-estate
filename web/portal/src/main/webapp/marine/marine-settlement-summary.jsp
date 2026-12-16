<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-settlement-summary: marine settlement after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Settlement" />
</jsp:include>
<div class="qnm-page qnm-marine-settlement">
  <h1>Marine Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Marine ref</th>
      <th>Deductible amount</th>
      <th>Expiry date</th>
      <th>Contact email</th>
      <th>Created by</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineSettlement.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-settlement.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineSettlement.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marineSettlement.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(marineSettlement.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${marineSettlement.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-settlement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineSettlement.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-settlement.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineSettlement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marineSettlement.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-settlement.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSettlement.expiryDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSettlement.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSettlement.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-settlement.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementNo">Settlement no</label>
    <input type="text" id="settlementNo" name="settlementNo" value="${fn:escapeXml(marineSettlement.settlementNo)}" />
    <span class="hint"><fmt:message key="hint.settlement-no" /></span>
  </div>
  <c:if test="${marineSettlement.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-settlement.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineSettlement.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-settlement.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${marineSettlement.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-settlement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSettlement.contactEmail == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSettlement.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSettlement.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-settlement.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineSettlement.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-settlement.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSettlement.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSettlement.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSettlement.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-settlement.voyage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
