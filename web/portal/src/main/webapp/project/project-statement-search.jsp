<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-statement-search: project statement after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Statement" />
</jsp:include>
<div class="qnm-page qnm-project-statement">
  <h1>Project Statement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Statement no</th>
      <th>Project ref</th>
      <th>Line count</th>
      <th>Port of loading</th>
      <th>Container count</th>
      <th>Status code</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectStatementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.statementNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectStatement.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-statement.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectStatement.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-statement.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectStatement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${projectStatement.statementNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-statement.statement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statementNo">Statement no</label>
    <input type="text" id="statementNo" name="statementNo" value="${fn:escapeXml(projectStatement.statementNo)}" />
    <span class="hint"><fmt:message key="hint.statement-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectStatement.lineCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectStatement.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectStatement.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-statement.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectStatement.projectRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectStatement.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectStatement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectStatement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectStatement.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectStatement.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-statement.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectStatement.expiryDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectStatement.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-statement.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectStatement.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-statement.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectStatement.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-statement.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectStatement.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectStatement.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectStatement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectStatement.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectStatement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${projectStatement.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectStatement.portOfLoading == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectStatement.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-statement.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${projectStatement.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-statement.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectStatement.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${projectStatement.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-statement.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectStatement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectStatement.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${projectStatement.statementNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-statement.statement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectStatement.cargoClass == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectStatement.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-statement.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectStatement.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-statement.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectStatement.containerCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectStatement.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectStatement.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-statement.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
