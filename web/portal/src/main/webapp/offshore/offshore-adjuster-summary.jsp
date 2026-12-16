<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-adjuster-summary: offshore adjuster after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Adjuster" />
</jsp:include>
<div class="qnm-page qnm-offshore-adjuster">
  <h1>Offshore Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Offshore ref</th>
      <th>Approved flag</th>
      <th>Container count</th>
      <th>Cargo class</th>
      <th>Created ts</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreAdjuster.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-adjuster.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAdjuster.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-adjuster.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAdjuster.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-adjuster.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreAdjuster.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAdjuster.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAdjuster.adjusterNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
