<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-statement-list: transit statement for sanction screening --%>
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
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitStatement.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${transitStatement.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-statement.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitStatement.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitStatement.grossAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitStatement.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitStatement.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-statement.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-statement.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-statement.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitStatement.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitStatement.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitStatement.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitStatement.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitStatement.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-statement.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-statement.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitStatement.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-statement.cancelled-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
