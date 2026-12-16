<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-commission-search: broker commission for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Commission" />
</jsp:include>
<div class="qnm-page qnm-broker-commission">
  <h1>Broker Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Broker ref</th>
      <th>Reserve amount</th>
      <th>Country code</th>
      <th>Port of discharge</th>
      <th>Priority</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerCommission.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-commission.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCommission.cargoClass == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCommission.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCommission.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCommission.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCommission.effectiveDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCommission.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCommission.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(brokerCommission.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
