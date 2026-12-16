<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-statement-detail: reinsurance statement for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Statement" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-statement">
  <h1>Reinsurance Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Reinsurance ref</th>
      <th>Port of discharge</th>
      <th>Insured name</th>
      <th>Vessel name</th>
      <th>Country code</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceStatement.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-statement.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceStatement.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-statement.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(reinsuranceStatement.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${reinsuranceStatement.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-statement.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceStatement.currencyCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceStatement.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceStatement.vesselName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceStatement.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceStatement.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-statement.surveyor-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
