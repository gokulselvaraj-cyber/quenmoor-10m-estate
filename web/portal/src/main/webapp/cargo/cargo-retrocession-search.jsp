<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-retrocession-search: cargo retrocession for the claims handler queue --%>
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
  <c:if test="${cargoRetrocession.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.retrocessionNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(cargoRetrocession.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoRetrocession.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${cargoRetrocession.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRetrocession.expiryDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRetrocession.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoRetrocession.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRetrocession.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(cargoRetrocession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(cargoRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoRetrocession.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(cargoRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(cargoRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${cargoRetrocession.retrocessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRetrocession.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(cargoRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:if test="${cargoRetrocession.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoRetrocession.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoRetrocession.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(cargoRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRetrocession.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(cargoRetrocession.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(cargoRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoRetrocession.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${cargoRetrocession.retrocessionNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-retrocession.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-retrocession.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRetrocession.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-retrocession.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRetrocession.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoRetrocession.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRetrocession.brokerRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
