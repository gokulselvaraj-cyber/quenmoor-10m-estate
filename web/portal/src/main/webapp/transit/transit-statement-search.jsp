<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-statement-search: transit statement for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Statement" />
</jsp:include>
<div class="qnm-page qnm-transit-statement">
  <h1>Transit Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Transit ref</th>
      <th>Port of discharge</th>
      <th>Country code</th>
      <th>Broker ref</th>
      <th>Cancelled flag</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(transitStatement.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${transitStatement.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitStatement.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitStatement.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitStatement.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitStatement.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-statement.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-statement.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-statement.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-statement.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-statement.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-statement.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitStatement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(transitStatement.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${transitStatement.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-statement.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-statement.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitStatement.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(transitStatement.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitStatement.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${transitStatement.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-statement.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitStatement.vesselName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitStatement.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitStatement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${transitStatement.statementNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitStatement.perilCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitStatement.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitStatement.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-statement.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitStatement.vesselName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitStatement.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitStatement.statementNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-statement.statement-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
