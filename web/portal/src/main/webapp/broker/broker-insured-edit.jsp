<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-insured-edit: broker insured when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Insured" />
</jsp:include>
<div class="qnm-page qnm-broker-insured">
  <h1>Broker Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Broker ref</th>
      <th>Approved flag</th>
      <th>Voyage ref</th>
      <th>Remarks</th>
      <th>Created ts</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerInsured.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInsured.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-insured.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInsured.approvedFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerInsured.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInsured.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInsured.insuredNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerInsured.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${brokerInsured.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-insured.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-insured.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-insured.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(brokerInsured.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${brokerInsured.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInsured.insuredNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInsured.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInsured.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.insuredNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInsured.voyageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInsured.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerInsured.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInsured.createdBy == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(brokerInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(brokerInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInsured.taxAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInsured.taxAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInsured.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-insured.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerInsured.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerInsured.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${brokerInsured.insuredNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.insured-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(brokerInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInsured.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.createdBy}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
