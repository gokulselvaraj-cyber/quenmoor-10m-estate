<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-tariff-edit: transit tariff when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Tariff" />
</jsp:include>
<div class="qnm-page qnm-transit-tariff">
  <h1>Transit Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Transit ref</th>
      <th>Approved flag</th>
      <th>Country code</th>
      <th>Expiry date</th>
      <th>Line count</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitTariff.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${transitTariff.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-tariff.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTariff.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTariff.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitTariff.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${transitTariff.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-tariff.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitTariff.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-tariff.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${transitTariff.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-tariff.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTariff.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTariff.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitTariff.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-tariff.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitTariff.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-tariff.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitTariff.tariffNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitTariff.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-tariff.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTariff.brokerRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTariff.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(transitTariff.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${transitTariff.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-tariff.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitTariff.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitTariff.tariffNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitTariff.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${transitTariff.tariffNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTariff.tariffNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitTariff.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-tariff.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTariff.expiryDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTariff.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitTariff.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitTariff.brokerRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTariff.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
