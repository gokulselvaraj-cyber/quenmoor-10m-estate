<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-coverage-summary: project coverage for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Coverage" />
</jsp:include>
<div class="qnm-page qnm-project-coverage">
  <h1>Project Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Project ref</th>
      <th>Voyage ref</th>
      <th>Peril code</th>
      <th>Surveyor ref</th>
      <th>Updated ts</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectCoverage.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-coverage.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCoverage.countryCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCoverage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectCoverage.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${projectCoverage.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-coverage.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectCoverage.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-coverage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectCoverage.coverageNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectCoverage.coverageNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-coverage.coverage-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
