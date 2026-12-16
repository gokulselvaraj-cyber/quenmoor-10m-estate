<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-rate-summary: cargo rate after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Rate" />
</jsp:include>
<div class="qnm-page qnm-cargo-rate">
  <h1>Cargo Rate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Rate no</th>
      <th>Cargo ref</th>
      <th>Created ts</th>
      <th>Sum insured</th>
      <th>Cargo class</th>
      <th>Treaty ref</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoRateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.rateNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoRate.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-rate.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRate.cargoRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoRate.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRate.netAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRate.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-rate.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRate.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-rate.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRate.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-rate.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRate.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-rate.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRate.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-rate.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRate.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-rate.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(cargoRate.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRate.insuredName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoRate.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRate.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoRate.grossAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoRate.insuredName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRate.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-rate.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRate.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-rate.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRate.cargoRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoRate.insuredName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRate.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-rate.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRate.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-rate.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRate.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoRate.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${cargoRate.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-rate.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(cargoRate.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${cargoRate.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-rate.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoRate.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoRate.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRate.netAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoRate.cargoRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoRate.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRate.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
