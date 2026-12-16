<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-clause-search: fleet clause when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Clause" />
</jsp:include>
<div class="qnm-page qnm-fleet-clause">
  <h1>Fleet Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Fleet ref</th>
      <th>Currency code</th>
      <th>Insured name</th>
      <th>Quantity</th>
      <th>Vessel name</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetClause.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetClause.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-clause.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClause.fleetRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetClause.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetClause.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-clause.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(fleetClause.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${fleetClause.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-clause.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClause.insuredName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClause.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetClause.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-clause.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClause.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-clause.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetClause.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${fleetClause.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-clause.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(fleetClause.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${fleetClause.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-clause.quantity.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
