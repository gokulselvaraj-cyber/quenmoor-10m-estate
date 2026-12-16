<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-retrocession-detail: offshore retrocession after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Retrocession" />
</jsp:include>
<div class="qnm-page qnm-offshore-retrocession">
  <h1>Offshore Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Offshore ref</th>
      <th>Lien flag</th>
      <th>Approved flag</th>
      <th>Quantity</th>
      <th>Priority</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreRetrocession.offshoreRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-retrocession.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRetrocession.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreRetrocession.retrocessionNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(offshoreRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${offshoreRetrocession.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRetrocession.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreRetrocession.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-retrocession.offshore-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
