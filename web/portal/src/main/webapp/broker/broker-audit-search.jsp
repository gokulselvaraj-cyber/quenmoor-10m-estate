<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-audit-search: broker audit so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Audit" />
</jsp:include>
<div class="qnm-page qnm-broker-audit">
  <h1>Broker Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Broker ref</th>
      <th>Country code</th>
      <th>Currency code</th>
      <th>Vessel name</th>
      <th>Sum insured</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerAudit.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerAudit.currencyCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAudit.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-audit.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(brokerAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAudit.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAudit.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-audit.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerAudit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAudit.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAudit.auditNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-audit.audit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerAudit.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerAudit.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
