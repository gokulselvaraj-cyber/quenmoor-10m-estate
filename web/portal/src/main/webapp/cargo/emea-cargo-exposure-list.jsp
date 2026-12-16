<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-cargo-exposure-list: emea cargo exposure after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Cargo Exposure" />
</jsp:include>
<div class="qnm-page qnm-emea-cargo-exposure">
  <h1>Emea Cargo Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Cargo ref</th>
      <th>Port of loading</th>
      <th>Updated ts</th>
      <th>Currency code</th>
      <th>Expiry date</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaCargoExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaCargoExposure.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-exposure.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoExposure.updatedTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoExposure.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoExposure.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoExposure.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoExposure.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-exposure.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoExposure.exposureNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoExposure.exposureNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaCargoExposure.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${emeaCargoExposure.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-exposure.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoExposure.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-exposure.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaCargoExposure.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoExposure.quantity == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoExposure.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoExposure.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-exposure.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoExposure.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-exposure.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaCargoExposure.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${emeaCargoExposure.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-exposure.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaCargoExposure.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${emeaCargoExposure.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-exposure.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoExposure.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-exposure.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoExposure.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-exposure.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaCargoExposure.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${emeaCargoExposure.exposureNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoExposure.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-exposure.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoExposure.expiryDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoExposure.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoExposure.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-exposure.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaCargoExposure.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${emeaCargoExposure.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-exposure.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaCargoExposure.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaCargoExposure.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoExposure.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoExposure.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoExposure.cargoRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoExposure.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoExposure.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-exposure.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoExposure.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoExposure.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
