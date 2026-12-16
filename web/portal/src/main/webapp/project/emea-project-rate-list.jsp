<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-rate-list: emea project rate for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Rate" />
</jsp:include>
<div class="qnm-page qnm-emea-project-rate">
  <h1>Emea Project Rate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Rate no</th>
      <th>Project ref</th>
      <th>Line count</th>
      <th>Priority</th>
      <th>Quantity</th>
      <th>Container count</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectRateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.rateNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaProjectRate.priority == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRate.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectRate.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-rate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRate.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-rate.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaProjectRate.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaProjectRate.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaProjectRate.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectRate.taxAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRate.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectRate.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-rate.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectRate.containerCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRate.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectRate.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-rate.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRate.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-rate.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectRate.containerCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRate.containerCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
