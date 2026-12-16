<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-audit-edit: fleet audit for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Audit" />
</jsp:include>
<div class="qnm-page qnm-fleet-audit">
  <h1>Fleet Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Fleet ref</th>
      <th>Expiry date</th>
      <th>Approved flag</th>
      <th>Broker ref</th>
      <th>Treaty ref</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetAudit.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${fleetAudit.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAudit.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-audit.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAudit.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-audit.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAudit.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-audit.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetAudit.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetAudit.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetAudit.auditNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAudit.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-audit.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetAudit.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetAudit.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetAudit.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-audit.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(fleetAudit.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${fleetAudit.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-audit.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(fleetAudit.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
