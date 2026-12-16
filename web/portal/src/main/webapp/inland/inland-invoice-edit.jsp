<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-invoice-edit: inland invoice before it reaches the ledger --%>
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
  <c:choose>
    <c:when test="${inlandInvoice.updatedTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInvoice.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-invoice.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInvoice.invoiceNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandInvoice.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandInvoice.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandInvoice.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-invoice.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandInvoice.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandInvoice.insuredName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandInvoice.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${inlandInvoice.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-invoice.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandInvoice.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandInvoice.quantity == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandInvoice.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${inlandInvoice.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-invoice.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandInvoice.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandInvoice.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-invoice.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandInvoice.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-invoice.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandInvoice.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandInvoice.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandInvoice.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandInvoice.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInvoice.inlandRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInvoice.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandInvoice.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandInvoice.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandInvoice.updatedTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandInvoice.updatedTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
