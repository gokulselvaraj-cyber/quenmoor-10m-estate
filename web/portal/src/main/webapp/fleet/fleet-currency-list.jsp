<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-currency-list: fleet currency for sanction screening --%>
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
  <c:if test="${fleetCurrency.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-currency.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCurrency.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetCurrency.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetCurrency.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCurrency.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCurrency.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetCurrency.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetCurrency.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCurrency.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-currency.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCurrency.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-currency.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCurrency.createdTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.createdTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
