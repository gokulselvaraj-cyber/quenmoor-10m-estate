<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-payment-search: inland payment for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Payment" />
</jsp:include>
<div class="qnm-page qnm-inland-payment">
  <h1>Inland Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Inland ref</th>
      <th>Created ts</th>
      <th>Port of loading</th>
      <th>Gross weight kg</th>
      <th>Status code</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandPaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(inlandPayment.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${inlandPayment.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-payment.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPayment.ratePct == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPayment.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-payment.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPayment.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-payment.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPayment.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-payment.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandPayment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandPayment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${inlandPayment.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-payment.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandPayment.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandPayment.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-payment.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandPayment.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPayment.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPayment.paymentNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-payment.payment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandPayment.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${inlandPayment.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-payment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPayment.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandPayment.inlandRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPayment.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-payment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPayment.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-payment.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPayment.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandPayment.createdTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandPayment.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandPayment.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPayment.portOfLoading == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPayment.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-payment.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPayment.portOfLoading == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandPayment.inlandRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandPayment.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPayment.priority}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
