<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-tariff-search: cargo tariff for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Tariff" />
</jsp:include>
<div class="qnm-page qnm-cargo-tariff">
  <h1>Cargo Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Cargo ref</th>
      <th>Effective date</th>
      <th>Reserve amount</th>
      <th>Cargo class</th>
      <th>Line count</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoTariff.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${cargoTariff.tariffNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoTariff.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-tariff.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoTariff.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${cargoTariff.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-tariff.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoTariff.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoTariff.settlementDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTariff.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoTariff.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTariff.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoTariff.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoTariff.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(cargoTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <c:if test="${cargoTariff.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-tariff.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoTariff.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-tariff.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoTariff.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoTariff.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoTariff.lineCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTariff.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoTariff.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-tariff.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoTariff.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${cargoTariff.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-tariff.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoTariff.currencyCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTariff.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoTariff.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoTariff.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTariff.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoTariff.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoTariff.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-tariff.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoTariff.effectiveDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTariff.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
