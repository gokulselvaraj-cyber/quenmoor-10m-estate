<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-hold-list: inland hold ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Hold" />
</jsp:include>
<div class="qnm-page qnm-inland-hold">
  <h1>Inland Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Inland ref</th>
      <th>Port of discharge</th>
      <th>Surveyor ref</th>
      <th>Deductible amount</th>
      <th>Sum insured</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandHold.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-hold.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandHold.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandHold.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandHold.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-hold.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandHold.netAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandHold.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandHold.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-hold.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandHold.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-hold.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandHold.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-hold.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandHold.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${inlandHold.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-hold.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(inlandHold.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandHold.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandHold.inlandRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandHold.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandHold.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-hold.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandHold.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-hold.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${inlandHold.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-hold.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandHold.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandHold.insuredName == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandHold.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandHold.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-hold.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandHold.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-hold.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandHold.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandHold.surveyorRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandHold.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandHold.holdNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-hold.hold-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandHold.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-hold.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandHold.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandHold.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${inlandHold.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-hold.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandHold.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${inlandHold.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-hold.sum-insured.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
