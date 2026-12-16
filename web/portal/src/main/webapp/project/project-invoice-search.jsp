<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-invoice-search: project invoice when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Invoice" />
</jsp:include>
<div class="qnm-page qnm-project-invoice">
  <h1>Project Invoice</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Invoice no</th>
      <th>Project ref</th>
      <th>Surveyor ref</th>
      <th>Net amount</th>
      <th>Tax amount</th>
      <th>Voyage ref</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectInvoiceList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.invoiceNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectInvoice.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-invoice.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectInvoice.invoiceNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(projectInvoice.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${projectInvoice.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-invoice.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectInvoice.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectInvoice.contactEmail == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInvoice.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInvoice.invoiceNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInvoice.portOfLoading == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInvoice.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInvoice.invoiceNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectInvoice.invoiceNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInvoice.projectRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInvoice.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectInvoice.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-invoice.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectInvoice.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-invoice.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectInvoice.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-invoice.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectInvoice.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-invoice.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectInvoice.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectInvoice.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectInvoice.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${projectInvoice.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-invoice.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectInvoice.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${projectInvoice.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-invoice.port-of-loading.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
