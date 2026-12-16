<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-invoice-list: inland invoice when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Invoice" />
</jsp:include>
<div class="qnm-page qnm-inland-invoice">
  <h1>Inland Invoice</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Invoice no</th>
      <th>Inland ref</th>
      <th>Created ts</th>
      <th>Net amount</th>
      <th>Gross amount</th>
      <th>Quantity</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandInvoiceList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.invoiceNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandInvoice.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandInvoice.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandInvoice.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${inlandInvoice.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-invoice.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInvoice.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-invoice.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandInvoice.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${inlandInvoice.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-invoice.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInvoice.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-invoice.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInvoice.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-invoice.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInvoice.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-invoice.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInvoice.invoiceNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInvoice.invoiceNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandInvoice.netAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.netAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
