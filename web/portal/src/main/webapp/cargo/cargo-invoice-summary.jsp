<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-invoice-summary: cargo invoice before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Invoice" />
</jsp:include>
<div class="qnm-page qnm-cargo-invoice">
  <h1>Cargo Invoice</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Invoice no</th>
      <th>Cargo ref</th>
      <th>Reserve amount</th>
      <th>Priority</th>
      <th>Lien flag</th>
      <th>Voyage ref</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoInvoiceList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.invoiceNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoInvoice.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-invoice.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInvoice.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-invoice.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoInvoice.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${cargoInvoice.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-invoice.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoInvoice.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${cargoInvoice.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-invoice.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoInvoice.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoInvoice.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${cargoInvoice.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-invoice.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInvoice.cargoRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInvoice.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInvoice.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-invoice.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInvoice.invoiceNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInvoice.invoiceNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInvoice.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-invoice.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInvoice.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-invoice.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoInvoice.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${cargoInvoice.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-invoice.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoInvoice.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoInvoice.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${cargoInvoice.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-invoice.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInvoice.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-invoice.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInvoice.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInvoice.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoInvoice.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoInvoice.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoInvoice.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-invoice.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInvoice.invoiceNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInvoice.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInvoice.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInvoice.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-invoice.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInvoice.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-invoice.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoInvoice.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="invoiceNo">Invoice no</label>
    <input type="text" id="invoiceNo" name="invoiceNo" value="${fn:escapeXml(cargoInvoice.invoiceNo)}" />
    <span class="hint"><fmt:message key="hint.invoice-no" /></span>
  </div>
  <c:if test="${cargoInvoice.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-invoice.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInvoice.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInvoice.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInvoice.invoiceNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInvoice.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-invoice.priority.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInvoice.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-invoice.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
