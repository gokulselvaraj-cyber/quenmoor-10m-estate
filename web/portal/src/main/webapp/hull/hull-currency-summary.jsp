<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-currency-summary: hull currency once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Currency" />
</jsp:include>
<div class="qnm-page qnm-hull-currency">
  <h1>Hull Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Hull ref</th>
      <th>Gross amount</th>
      <th>Effective date</th>
      <th>Voyage ref</th>
      <th>Expiry date</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullCurrency.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-currency.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(hullCurrency.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${hullCurrency.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-currency.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullCurrency.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-currency.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCurrency.portOfLoading == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCurrency.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCurrency.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-currency.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullCurrency.currencyNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-currency.currency-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCurrency.portOfLoading == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCurrency.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCurrency.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-currency.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCurrency.portOfLoading == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCurrency.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullCurrency.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCurrency.currencyNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCurrency.currencyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCurrency.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-currency.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullCurrency.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${hullCurrency.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-currency.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullCurrency.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-currency.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullCurrency.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-currency.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullCurrency.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullCurrency.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCurrency.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCurrency.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(hullCurrency.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullCurrency.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
