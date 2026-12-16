<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-hold-edit: storage hold so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Hold" />
</jsp:include>
<div class="qnm-page qnm-storage-hold">
  <h1>Storage Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Storage ref</th>
      <th>Net amount</th>
      <th>Contact email</th>
      <th>Treaty ref</th>
      <th>Approved flag</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageHold.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-hold.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageHold.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageHold.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${storageHold.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-hold.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(storageHold.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageHold.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${storageHold.deductibleAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageHold.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageHold.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="holdNo">Hold no</label>
    <input type="text" id="holdNo" name="holdNo" value="${fn:escapeXml(storageHold.holdNo)}" />
    <span class="hint"><fmt:message key="hint.hold-no" /></span>
  </div>
  <c:if test="${storageHold.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-hold.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageHold.holdNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageHold.holdNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageHold.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageHold.holdNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-hold.hold-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageHold.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="holdNo">Hold no</label>
    <input type="text" id="holdNo" name="holdNo" value="${fn:escapeXml(storageHold.holdNo)}" />
    <span class="hint"><fmt:message key="hint.hold-no" /></span>
  </div>
  <c:if test="${storageHold.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageHold.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-hold.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storageHold.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageHold.insuredName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageHold.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageHold.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="holdNo">Hold no</label>
    <input type="text" id="holdNo" name="holdNo" value="${fn:escapeXml(storageHold.holdNo)}" />
    <span class="hint"><fmt:message key="hint.hold-no" /></span>
  </div>
  <c:if test="${storageHold.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storageHold.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-hold.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageHold.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-hold.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageHold.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageHold.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageHold.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageHold.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${storageHold.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageHold.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="holdNo">Hold no</label>
    <input type="text" id="holdNo" name="holdNo" value="${fn:escapeXml(storageHold.holdNo)}" />
    <span class="hint"><fmt:message key="hint.hold-no" /></span>
  </div>
  <c:if test="${storageHold.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageHold.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${storageHold.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-hold.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storageHold.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${storageHold.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-hold.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageHold.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${storageHold.contactEmail == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageHold.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageHold.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(storageHold.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${storageHold.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-hold.currency-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
