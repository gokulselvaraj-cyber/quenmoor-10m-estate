<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-tariff-edit: cargo tariff for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Tariff" />
</jsp:include>
<div class="qnm-page qnm-cargo-tariff">
  <h1>Cargo Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Cargo ref</th>
      <th>Effective date</th>
      <th>Reserve amount</th>
      <th>Cargo class</th>
      <th>Line count</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoTariff.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-tariff.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${cargoTariff.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-tariff.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoTariff.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${cargoTariff.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-tariff.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoTariff.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-tariff.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoTariff.tariffNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTariff.tariffNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(cargoTariff.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${cargoTariff.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-tariff.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoTariff.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-tariff.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoTariff.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
