<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-audit-list: marine audit for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Audit" />
</jsp:include>
<div class="qnm-page qnm-marine-audit">
  <h1>Marine Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Marine ref</th>
      <th>Vessel name</th>
      <th>Port of loading</th>
      <th>Broker ref</th>
      <th>Tax amount</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineAudit.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAudit.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAudit.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineAudit.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAudit.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAudit.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineAudit.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineAudit.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineAudit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
