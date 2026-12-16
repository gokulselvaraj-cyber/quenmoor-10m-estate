<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-tariff-search: project tariff after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Tariff" />
</jsp:include>
<div class="qnm-page qnm-project-tariff">
  <h1>Project Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Project ref</th>
      <th>Peril code</th>
      <th>Surveyor ref</th>
      <th>Line count</th>
      <th>Tax amount</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectTariff.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-tariff.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectTariff.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-tariff.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectTariff.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectTariff.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${projectTariff.priority == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTariff.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectTariff.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-tariff.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectTariff.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-tariff.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectTariff.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTariff.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(projectTariff.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(projectTariff.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${projectTariff.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-tariff.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${projectTariff.tariffNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-tariff.tariff-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
