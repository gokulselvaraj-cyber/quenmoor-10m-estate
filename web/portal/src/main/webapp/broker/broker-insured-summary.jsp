<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-insured-summary: broker insured for the claims handler queue --%>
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
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerInsured.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInsured.remarks == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInsured.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInsured.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-insured.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(brokerInsured.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInsured.createdTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInsured.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInsured.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInsured.insuredNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInsured.voyageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerInsured.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInsured.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInsured.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-insured.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerInsured.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${brokerInsured.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(brokerInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerInsured.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInsured.insuredNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInsured.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInsured.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInsured.createdTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInsured.contactEmail == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerInsured.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerInsured.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-insured.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerInsured.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${brokerInsured.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-insured.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerInsured.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInsured.remarks == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInsured.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInsured.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-insured.created-by.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
