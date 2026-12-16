<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-carrier-detail: cargo carrier when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Carrier" />
</jsp:include>
<div class="qnm-page qnm-cargo-carrier">
  <h1>Cargo Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Cargo ref</th>
      <th>Cargo class</th>
      <th>Deductible amount</th>
      <th>Tax amount</th>
      <th>Sum insured</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoCarrier.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-carrier.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-carrier.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-carrier.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCarrier.insuredName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCarrier.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCarrier.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-carrier.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-carrier.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-carrier.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoCarrier.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${cargoCarrier.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCarrier.remarks == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCarrier.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoCarrier.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCarrier.cargoRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCarrier.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoCarrier.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(cargoCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <c:if test="${cargoCarrier.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-carrier.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-carrier.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-carrier.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-carrier.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCarrier.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCarrier.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoCarrier.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCarrier.cargoRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCarrier.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoCarrier.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${cargoCarrier.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-carrier.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCarrier.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-carrier.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCarrier.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCarrier.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoCarrier.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCarrier.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(cargoCarrier.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCarrier.remarks == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCarrier.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCarrier.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-carrier.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
