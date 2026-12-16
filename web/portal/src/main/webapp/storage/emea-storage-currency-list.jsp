<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-currency-list: emea storage currency for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Currency" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-currency">
  <h1>Emea Storage Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Storage ref</th>
      <th>Remarks</th>
      <th>Net amount</th>
      <th>Reserve amount</th>
      <th>Contact email</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageCurrency.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageCurrency.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCurrency.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageCurrency.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-currency.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-currency.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaStorageCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaStorageCurrency.currencyNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-currency.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageCurrency.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageCurrency.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCurrency.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaStorageCurrency.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaStorageCurrency.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-currency.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.currencyNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-currency.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageCurrency.priority == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCurrency.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageCurrency.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-currency.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaStorageCurrency.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaStorageCurrency.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-currency.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-currency.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageCurrency.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaStorageCurrency.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(emeaStorageCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <c:if test="${emeaStorageCurrency.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-currency.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-currency.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(emeaStorageCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <c:if test="${emeaStorageCurrency.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-currency.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-currency.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageCurrency.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCurrency.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageCurrency.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-currency.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-currency.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-currency.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCurrency.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-currency.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageCurrency.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
