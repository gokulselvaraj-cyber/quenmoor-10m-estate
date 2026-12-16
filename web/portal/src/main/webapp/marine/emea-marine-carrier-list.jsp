<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-carrier-list: emea marine carrier before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Carrier" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-carrier">
  <h1>Emea Marine Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Marine ref</th>
      <th>Container count</th>
      <th>Priority</th>
      <th>Deductible amount</th>
      <th>Net amount</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaMarineCarrier.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-carrier.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineCarrier.containerCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCarrier.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineCarrier.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-carrier.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineCarrier.settlementDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCarrier.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineCarrier.containerCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineCarrier.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineCarrier.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-carrier.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineCarrier.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-carrier.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
