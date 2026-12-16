<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-condition-summary: marine condition ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Condition" />
</jsp:include>
<div class="qnm-page qnm-marine-condition">
  <h1>Marine Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Marine ref</th>
      <th>Quantity</th>
      <th>Voyage ref</th>
      <th>Reserve amount</th>
      <th>Tax amount</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineCondition.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCondition.conditionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineCondition.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-condition.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${marineCondition.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-condition.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineCondition.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-condition.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCondition.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCondition.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCondition.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCondition.taxAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCondition.taxAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
