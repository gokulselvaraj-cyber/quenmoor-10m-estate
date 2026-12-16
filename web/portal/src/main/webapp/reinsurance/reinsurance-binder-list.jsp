<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-binder-list: reinsurance binder so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Binder" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-binder">
  <h1>Reinsurance Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Reinsurance ref</th>
      <th>Gross amount</th>
      <th>Broker ref</th>
      <th>Quantity</th>
      <th>Net amount</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${reinsuranceBinder.reinsuranceRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBinder.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceBinder.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBinder.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceBinder.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBinder.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceBinder.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-binder.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceBinder.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-binder.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceBinder.binderNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceBinder.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-binder.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceBinder.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBinder.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceBinder.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsuranceBinder.binderNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceBinder.grossAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBinder.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(reinsuranceBinder.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceBinder.grossWeightKg == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBinder.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceBinder.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-binder.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(reinsuranceBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceBinder.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceBinder.binderNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceBinder.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-binder.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="binderNo">Binder no</label>
    <input type="text" id="binderNo" name="binderNo" value="${fn:escapeXml(reinsuranceBinder.binderNo)}" />
    <span class="hint"><fmt:message key="hint.binder-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceBinder.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceBinder.binderNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceBinder.binderNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
