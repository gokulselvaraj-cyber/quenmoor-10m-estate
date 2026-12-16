<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-audit-summary: marine audit when the surveyor report arrives --%>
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
    <c:when test="${marineAudit.vesselName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAudit.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineAudit.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineAudit.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineAudit.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineAudit.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-audit.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineAudit.auditNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineAudit.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineAudit.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-audit.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAudit.reserveAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAudit.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-audit.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineAudit.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-audit.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineAudit.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-audit.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineAudit.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${marineAudit.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-audit.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineAudit.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-audit.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(marineAudit.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineAudit.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAudit.auditNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAudit.auditNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAudit.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-audit.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAudit.reserveAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
