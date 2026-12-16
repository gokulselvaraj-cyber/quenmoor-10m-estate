<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-payment-list: storage payment for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Payment" />
</jsp:include>
<div class="qnm-page qnm-storage-payment">
  <h1>Storage Payment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Payment no</th>
      <th>Storage ref</th>
      <th>Voyage ref</th>
      <th>Created ts</th>
      <th>Insured name</th>
      <th>Net amount</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storagePaymentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.paymentNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="paymentNo">Payment no</label>
    <input type="text" id="paymentNo" name="paymentNo" value="${fn:escapeXml(storagePayment.paymentNo)}" />
    <span class="hint"><fmt:message key="hint.payment-no" /></span>
  </div>
  <c:if test="${storagePayment.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-payment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storagePayment.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-payment.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storagePayment.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storagePayment.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storagePayment.storageRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePayment.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-payment.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storagePayment.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${storagePayment.storageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePayment.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-payment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePayment.ratePct == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePayment.netAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePayment.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-payment.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storagePayment.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-payment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePayment.paymentNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.paymentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storagePayment.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${storagePayment.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-payment.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePayment.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePayment.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePayment.cargoClass == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePayment.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-payment.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storagePayment.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storagePayment.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${storagePayment.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePayment.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-payment.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePayment.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePayment.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-payment.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storagePayment.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-payment.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePayment.lienFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePayment.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
