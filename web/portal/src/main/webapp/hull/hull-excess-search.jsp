<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-excess-search: hull excess for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Excess" />
</jsp:include>
<div class="qnm-page qnm-hull-excess">
  <h1>Hull Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Hull ref</th>
      <th>Tax amount</th>
      <th>Cargo class</th>
      <th>Rate pct</th>
      <th>Gross weight kg</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullExcess.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullExcess.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(hullExcess.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${hullExcess.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-excess.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullExcess.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-excess.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(hullExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(hullExcess.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullExcess.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(hullExcess.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${hullExcess.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-excess.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullExcess.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-excess.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullExcess.excessNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.excessNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullExcess.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullExcess.quantity == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExcess.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-excess.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullExcess.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-excess.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullExcess.excessNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullExcess.excessNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-excess.excess-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullExcess.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullExcess.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${hullExcess.taxAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullExcess.quantity == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullExcess.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${hullExcess.ratePct == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExcess.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-excess.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(hullExcess.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${hullExcess.excessNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.excessNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExcess.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-excess.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullExcess.cargoClass == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExcess.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-excess.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullExcess.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-excess.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullExcess.updatedTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExcess.excessNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-excess.excess-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
