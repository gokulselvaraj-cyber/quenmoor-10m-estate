<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-retrocession-edit: cargo retrocession after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Retrocession" />
</jsp:include>
<div class="qnm-page qnm-cargo-retrocession">
  <h1>Cargo Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Cargo ref</th>
      <th>Country code</th>
      <th>Broker ref</th>
      <th>Port of discharge</th>
      <th>Lien flag</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoRetrocession.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-retrocession.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRetrocession.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${cargoRetrocession.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${cargoRetrocession.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoRetrocession.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRetrocession.portOfDischarge == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoRetrocession.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(cargoRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${cargoRetrocession.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(cargoRetrocession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRetrocession.currencyCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRetrocession.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(cargoRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRetrocession.retrocessionNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRetrocession.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRetrocession.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoRetrocession.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${cargoRetrocession.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-retrocession.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.cargo-class.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
