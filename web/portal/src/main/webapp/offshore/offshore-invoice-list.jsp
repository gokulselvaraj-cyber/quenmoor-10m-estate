<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-invoice-list: offshore invoice for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Invoice" />
</jsp:include>
<div class="qnm-page qnm-offshore-invoice">
  <h1>Offshore Invoice</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Invoice no</th>
      <th>Offshore ref</th>
      <th>Voyage ref</th>
      <th>Surveyor ref</th>
      <th>Priority</th>
      <th>Container count</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreInvoiceList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.invoiceNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreInvoice.invoiceNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-invoice.invoice-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInvoice.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-invoice.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInvoice.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-invoice.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInvoice.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-invoice.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInvoice.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-invoice.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInvoice.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInvoice.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreInvoice.invoiceNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInvoice.invoiceNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreInvoice.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshoreInvoice.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-invoice.priority.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInvoice.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-invoice.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInvoice.offshoreRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInvoice.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInvoice.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-invoice.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInvoice.invoiceNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInvoice.invoiceNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInvoice.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-invoice.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
