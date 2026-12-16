<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-condition-detail: offshore condition after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Condition" />
</jsp:include>
<div class="qnm-page qnm-offshore-condition">
  <h1>Offshore Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Offshore ref</th>
      <th>Surveyor ref</th>
      <th>Created by</th>
      <th>Port of discharge</th>
      <th>Reserve amount</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreCondition.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-condition.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(offshoreCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
  <c:if test="${offshoreCondition.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-condition.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreCondition.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${offshoreCondition.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.conditionNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCondition.reserveAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreCondition.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
