<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-invoice-edit: transit invoice for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Invoice" />
</jsp:include>
<div class="qnm-page qnm-transit-invoice">
  <h1>Transit Invoice</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Invoice no</th>
      <th>Transit ref</th>
      <th>Quantity</th>
      <th>Created ts</th>
      <th>Lien flag</th>
      <th>Rate pct</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitInvoiceList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.invoiceNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitInvoice.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-invoice.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(transitInvoice.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${transitInvoice.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-invoice.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInvoice.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInvoice.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInvoice.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-invoice.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${transitInvoice.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-invoice.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitInvoice.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(transitInvoice.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInvoice.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInvoice.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInvoice.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-invoice.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="invoiceNo">Invoice no</label>
    <input type="text" id="invoiceNo" name="invoiceNo" value="${fn:escapeXml(transitInvoice.invoiceNo)}" />
    <span class="hint"><fmt:message key="hint.invoice-no" /></span>
  </div>
  <c:if test="${transitInvoice.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-invoice.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitInvoice.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInvoice.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInvoice.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInvoice.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-invoice.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInvoice.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-invoice.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitInvoice.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${transitInvoice.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-invoice.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${transitInvoice.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-invoice.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitInvoice.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(transitInvoice.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInvoice.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInvoice.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitInvoice.createdTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInvoice.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInvoice.invoiceNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitInvoice.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-invoice.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitInvoice.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInvoice.vesselName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInvoice.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitInvoice.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInvoice.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitInvoice.transitRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInvoice.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitInvoice.quantity == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInvoice.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInvoice.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-invoice.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(transitInvoice.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
