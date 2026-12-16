<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-tariff-summary: marine tariff before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Tariff" />
</jsp:include>
<div class="qnm-page qnm-marine-tariff">
  <h1>Marine Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Marine ref</th>
      <th>Gross amount</th>
      <th>Deductible amount</th>
      <th>Net amount</th>
      <th>Rate pct</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineTariff.tariffNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineTariff.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-tariff.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineTariff.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-tariff.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineTariff.remarks == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineTariff.netAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineTariff.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-tariff.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineTariff.marineRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTariff.marineRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
