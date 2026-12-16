<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-currency-search: fleet currency ahead of the audit cut-off --%>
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
    <c:when test="${fleetCurrency.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCurrency.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-currency.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(fleetCurrency.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${fleetCurrency.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-currency.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(fleetCurrency.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${fleetCurrency.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-currency.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetCurrency.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${fleetCurrency.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(fleetCurrency.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${fleetCurrency.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(fleetCurrency.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${fleetCurrency.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCurrency.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${fleetCurrency.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(fleetCurrency.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCurrency.createdBy == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCurrency.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCurrency.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCurrency.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetCurrency.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetCurrency.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-currency.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
