<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-currency-list: offshore currency ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Currency" />
</jsp:include>
<div class="qnm-page qnm-offshore-currency">
  <h1>Offshore Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Offshore ref</th>
      <th>Country code</th>
      <th>Line count</th>
      <th>Broker ref</th>
      <th>Voyage ref</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreCurrency.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-currency.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCurrency.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCurrency.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCurrency.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-currency.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCurrency.currencyNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCurrency.currencyNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(offshoreCurrency.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreCurrency.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${offshoreCurrency.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-currency.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCurrency.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-currency.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCurrency.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCurrency.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(offshoreCurrency.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${offshoreCurrency.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-currency.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCurrency.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-currency.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(offshoreCurrency.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${offshoreCurrency.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-currency.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCurrency.currencyNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCurrency.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCurrency.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCurrency.grossAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCurrency.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCurrency.currencyNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-currency.currency-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(offshoreCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCurrency.quantity == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCurrency.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCurrency.offshoreRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCurrency.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
