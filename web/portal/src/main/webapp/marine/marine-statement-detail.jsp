<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-statement-detail: marine statement for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Statement" />
</jsp:include>
<div class="qnm-page qnm-marine-statement">
  <h1>Marine Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Marine ref</th>
      <th>Reserve amount</th>
      <th>Vessel name</th>
      <th>Surveyor ref</th>
      <th>Created ts</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineStatement.statementNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineStatement.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-statement.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineStatement.statementNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineStatement.statementNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineStatement.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-statement.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineStatement.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${marineStatement.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-statement.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineStatement.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-statement.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineStatement.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-statement.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineStatement.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-statement.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineStatement.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineStatement.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineStatement.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-statement.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineStatement.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-statement.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineStatement.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-statement.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineStatement.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-statement.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(marineStatement.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineStatement.portOfLoading == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineStatement.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineStatement.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-statement.sum-insured.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
