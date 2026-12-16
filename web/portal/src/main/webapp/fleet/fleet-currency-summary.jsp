<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-currency-summary: fleet currency ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Currency" />
</jsp:include>
<div class="qnm-page qnm-fleet-currency">
  <h1>Fleet Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Fleet ref</th>
      <th>Currency code</th>
      <th>Created ts</th>
      <th>Deductible amount</th>
      <th>Cancelled flag</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetCurrency.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCurrency.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.currencyNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.currency-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetCurrency.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(fleetCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCurrency.quantity == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCurrency.statusCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCurrency.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCurrency.createdTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCurrency.fleetRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetCurrency.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCurrency.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
